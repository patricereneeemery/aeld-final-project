#include "server.h"
#include "monitor.h"
#include "network.h"
#include "shutdown.h"

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define POLL_TIMEOUT_MS 1000
#define CLIENT_TIMEOUT_SECONDS 1

/*
 * Active TCP Client Tracking
 *
 * The server waits for all client
 * handlers before returning to main().
 */
static pthread_mutex_t client_mutex =
    PTHREAD_MUTEX_INITIALIZER;

static pthread_cond_t client_cond =
    PTHREAD_COND_INITIALIZER;

static unsigned int active_clients = 0;


/*
 * Send a complete text response.
 *
 * MSG_NOSIGNAL prevents SIGPIPE
 * when the client disconnects.
 */
static void send_text(
    int client_fd,
    const char *response)
{
    size_t length = strlen(response);
    size_t sent_total = 0;

    while (sent_total < length)
    {
        ssize_t sent = send(
            client_fd,
            response + sent_total,
            length - sent_total,
            MSG_NOSIGNAL);

        if (sent < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            return;
        }

        if (sent == 0)
        {
            return;
        }

        sent_total += (size_t)sent;
    }
}


/*
 * Notify the TCP server that
 * a client handler has finished.
 */
static void client_finished(void)
{
    pthread_mutex_lock(&client_mutex);

    active_clients--;

    if (active_clients == 0)
    {
        pthread_cond_signal(&client_cond);
    }

    pthread_mutex_unlock(&client_mutex);
}


/*
 * TCP Client Handler
 *
 * Handles commands until:
 *
 * - Client disconnects
 * - QUIT is received
 * - Application shutdown is requested
 * - A socket error occurs
 */
void *client_handler(void *arg)
{
    int client_fd = *(int *)arg;

    char buffer[BUFFER_SIZE];

    free(arg);

    while (!atomic_load(&shutdown_requested))
    {
        ssize_t bytes_received;

        memset(
            buffer,
            0,
            sizeof(buffer));

        bytes_received = recv(
            client_fd,
            buffer,
            sizeof(buffer) - 1,
            0);

        /*
         * Handle receive timeout.
         */
        if (bytes_received < 0)
        {
            if (errno == EINTR ||
                errno == EAGAIN ||
                errno == EWOULDBLOCK)
            {
                continue;
            }

            perror("TCP recv");
            break;
        }

        /*
         * Client disconnected.
         */
        if (bytes_received == 0)
        {
            break;
        }

        buffer[bytes_received] = '\0';

        /*
         * Remove newline characters.
         */
        buffer[strcspn(
            buffer,
            "\r\n")] = '\0';

        if (atomic_load(&shutdown_requested))
        {
            break;
        }

        /*
         * QUIT Command
         */
        if (strncmp(buffer, "QUIT", 4) == 0)
        {
            send_text(
                client_fd,
                "GOODBYE\n");

            break;
        }

        /*
         * INFO Command
         */
        else if (strncmp(buffer, "INFO", 4) == 0)
        {
            char hostname[64] = {0};
            char response[128];

            get_hostname_value(
                hostname,
                sizeof(hostname));

            snprintf(
                response,
                sizeof(response),
                "HOSTNAME=%s\n"
                "VERSION=1.0\n",
                hostname);

            send_text(client_fd, response);
        }

        /*
         * STATUS Command
         */
        else if (strncmp(buffer, "STATUS", 6) == 0)
        {
            char hostname[64] = {0};
            char response[512];

            get_hostname_value(
                hostname,
                sizeof(hostname));

            snprintf(
                response,
                sizeof(response),
                "HOSTNAME=%s\n"
                "CPU=%.2f\n"
                "MEMORY=%.2f\n"
                "DISK=%.2f\n"
                "LOAD=%.2f\n"
                "UPTIME=%d\n",
                hostname,
                get_cpu_usage(),
                get_memory_usage_percent(),
                get_disk_usage_percent(),
                get_load_average(),
                get_uptime_seconds());

            send_text(client_fd, response);
        }

        /*
         * CPU Command
         */
        else if (strncmp(buffer, "CPU", 3) == 0)
        {
            char response[64];

            snprintf(
                response,
                sizeof(response),
                "CPU=%.2f\n",
                get_cpu_usage());

            send_text(client_fd, response);
        }

        /*
         * MEMORY Command
         */
        else if (strncmp(buffer, "MEMORY", 6) == 0)
        {
            char response[64];

            snprintf(
                response,
                sizeof(response),
                "MEMORY=%.2f\n",
                get_memory_usage_percent());

            send_text(client_fd, response);
        }

        /*
         * DISK Command
         */
        else if (strncmp(buffer, "DISK", 4) == 0)
        {
            char response[64];

            snprintf(
                response,
                sizeof(response),
                "DISK=%.2f\n",
                get_disk_usage_percent());

            send_text(client_fd, response);
        }

        /*
         * LOAD Command
         */
        else if (strncmp(buffer, "LOAD", 4) == 0)
        {
            char response[64];

            snprintf(
                response,
                sizeof(response),
                "LOAD=%.2f\n",
                get_load_average());

            send_text(client_fd, response);
        }

        /*
         * UPTIME Command
         */
        else if (strncmp(buffer, "UPTIME", 6) == 0)
        {
            char response[64];

            snprintf(
                response,
                sizeof(response),
                "UPTIME=%d\n",
                get_uptime_seconds());

            send_text(client_fd, response);
        }

        /*
         * HOSTNAME Command
         */
        else if (strncmp(buffer, "HOSTNAME", 8) == 0)
        {
            char hostname[64] = {0};
            char response[128];

            get_hostname_value(
                hostname,
                sizeof(hostname));

            snprintf(
                response,
                sizeof(response),
                "HOSTNAME=%s\n",
                hostname);

            send_text(client_fd, response);
        }

        /*
         * NETWORK Command
         *
         * Supports wlan0 and eth0.
         */
        else if (strncmp(buffer, "NETWORK", 7) == 0)
        {
            char wlan_status[32] = {0};
            char wlan_ip[64] = {0};

            char eth_status[32] = {0};
            char eth_ip[64] = {0};

            char response[512];

            get_interface_status(
                "wlan0",
                wlan_status,
                sizeof(wlan_status));

            get_ip_address(
                "wlan0",
                wlan_ip,
                sizeof(wlan_ip));

            get_interface_status(
                "eth0",
                eth_status,
                sizeof(eth_status));

            get_ip_address(
                "eth0",
                eth_ip,
                sizeof(eth_ip));

            snprintf(
                response,
                sizeof(response),
                "WLAN0_STATUS=%s\n"
                "WLAN0_IP=%s\n"
                "ETH0_STATUS=%s\n"
                "ETH0_IP=%s\n"
                "WLAN0_RX=%llu\n"
                "WLAN0_TX=%llu\n"
                "ETH0_RX=%llu\n"
                "ETH0_TX=%llu\n",
                wlan_status,
                wlan_ip,
                eth_status,
                eth_ip,
                get_rx_bytes("wlan0"),
                get_tx_bytes("wlan0"),
                get_rx_bytes("eth0"),
                get_tx_bytes("eth0"));

            send_text(client_fd, response);
        }

        /*
         * Unknown Command
         */
        else
        {
            send_text(
                client_fd,
                "ERROR: Unknown command\n");
        }
    }

    /*
     * Close client connection.
     */
    close(client_fd);

    /*
     * Notify server of completion.
     */
    client_finished();

    return NULL;
}


/*
 * TCP Server
 *
 * Uses poll() to check for
 * incoming connections without
 * blocking indefinitely.
 *
 * Waits for active client handlers
 * before returning to main().
 */
int server_run(int port)
{
    int server_fd;
    int option = 1;
    int flags;
    int status = 0;

    struct sockaddr_in server_addr;
    struct pollfd pfd;

    pthread_attr_t thread_attr;

    /*
     * Create server socket.
     */
    server_fd = socket(
        AF_INET,
        SOCK_STREAM,
        0);

    if (server_fd < 0)
    {
        perror("TCP socket");
        return -1;
    }

    /*
     * Allow socket address reuse.
     */
    if (setsockopt(
            server_fd,
            SOL_SOCKET,
            SO_REUSEADDR,
            &option,
            sizeof(option)) < 0)
    {
        perror("TCP setsockopt");
        close(server_fd);
        return -1;
    }

    /*
     * Configure nonblocking socket.
     */
    flags = fcntl(
        server_fd,
        F_GETFL,
        0);

    if (flags < 0 ||
        fcntl(
            server_fd,
            F_SETFL,
            flags | O_NONBLOCK) < 0)
    {
        perror("TCP fcntl");
        close(server_fd);
        return -1;
    }

    /*
     * Configure server address.
     */
    memset(
        &server_addr,
        0,
        sizeof(server_addr));

    server_addr.sin_family = AF_INET;

    server_addr.sin_addr.s_addr =
        INADDR_ANY;

    server_addr.sin_port =
        htons(port);

    /*
     * Bind socket.
     */
    if (bind(
            server_fd,
            (struct sockaddr *)&server_addr,
            sizeof(server_addr)) < 0)
    {
        perror("TCP bind");
        close(server_fd);
        return -1;
    }

    /*
     * Begin listening.
     */
    if (listen(server_fd, 10) < 0)
    {
        perror("TCP listen");
        close(server_fd);
        return -1;
    }

    /*
     * Configure detached client threads.
     *
     * Active clients are still tracked
     * using a mutex and condition variable.
     */
    if (pthread_attr_init(&thread_attr) != 0)
    {
        fprintf(
            stderr,
            "Failed to initialize TCP thread attributes\n");

        close(server_fd);
        return -1;
    }

    if (pthread_attr_setdetachstate(
            &thread_attr,
            PTHREAD_CREATE_DETACHED) != 0)
    {
        fprintf(
            stderr,
            "Failed to configure detached TCP threads\n");

        pthread_attr_destroy(&thread_attr);
        close(server_fd);
        return -1;
    }

    printf(
        "Listening on port %d\n",
        port);

    /*
     * Configure poll().
     */
    pfd.fd = server_fd;
    pfd.events = POLLIN;

    /*
     * Main TCP Server Loop
     */
    while (!atomic_load(&shutdown_requested))
    {
        int poll_result;
        int client_fd;

        pthread_t thread;

        struct timeval timeout = {
            .tv_sec = CLIENT_TIMEOUT_SECONDS,
            .tv_usec = 0
        };

        pfd.revents = 0;

        /*
         * Check for incoming connections.
         *
         * Timeout: 1000 milliseconds.
         */
        poll_result = poll(
            &pfd,
            1,
            POLL_TIMEOUT_MS);

        if (poll_result < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            perror("TCP poll");
            status = -1;
            break;
        }

        /*
         * Poll timeout.
         *
         * Check shutdown flag again.
         */
        if (poll_result == 0)
        {
            continue;
        }

        /*
         * Detect listening socket errors.
         */
        if (pfd.revents &
            (POLLERR | POLLHUP | POLLNVAL))
        {
            fprintf(
                stderr,
                "TCP listening socket error\n");

            status = -1;
            break;
        }

        if (!(pfd.revents & POLLIN))
        {
            continue;
        }

        if (atomic_load(&shutdown_requested))
        {
            break;
        }

        /*
         * Accept connection.
         */
        client_fd = accept(
            server_fd,
            NULL,
            NULL);

        if (client_fd < 0)
        {
            if (errno == EINTR ||
                errno == EAGAIN ||
                errno == EWOULDBLOCK)
            {
                continue;
            }

            perror("TCP accept");
            status = -1;
            break;
        }

        /*
         * Configure client timeouts.
         */
        if (setsockopt(
                client_fd,
                SOL_SOCKET,
                SO_RCVTIMEO,
                &timeout,
                sizeof(timeout)) < 0 ||
            setsockopt(
                client_fd,
                SOL_SOCKET,
                SO_SNDTIMEO,
                &timeout,
                sizeof(timeout)) < 0)
        {
            perror("TCP client timeout");

            close(client_fd);
            continue;
        }

        /*
         * Do not accept new work after
         * shutdown has been requested.
         */
        if (atomic_load(&shutdown_requested))
        {
            close(client_fd);
            break;
        }

        /*
         * Allocate client descriptor.
         */
        int *client_arg =
            malloc(sizeof(*client_arg));

        if (client_arg == NULL)
        {
            perror("TCP malloc");

            close(client_fd);
            continue;
        }

        *client_arg = client_fd;

        /*
         * Register active client.
         *
         * Increment before creating
         * the thread to avoid races.
         */
        pthread_mutex_lock(&client_mutex);

        active_clients++;

        pthread_mutex_unlock(&client_mutex);

        /*
         * Create client handler.
         */
        int create_result = pthread_create(
            &thread,
            &thread_attr,
            client_handler,
            client_arg);

        if (create_result != 0)
        {
            fprintf(
                stderr,
                "TCP pthread_create failed: %s\n",
                strerror(create_result));

            close(client_fd);
            free(client_arg);

            /*
             * Undo active client registration.
             */
            client_finished();

            continue;
        }

        /*
         * Thread is already detached
         * through thread_attr.
         */
    }

    /*
     * Stop accepting connections.
     */
    close(server_fd);

    pthread_attr_destroy(&thread_attr);

    /*
     * Wait for all active client
     * handlers to terminate.
     */
    pthread_mutex_lock(&client_mutex);

    while (active_clients > 0)
    {
        pthread_cond_wait(
            &client_cond,
            &client_mutex);
    }

    pthread_mutex_unlock(&client_mutex);

    printf("TCP server shutting down\n");

    return status;
}
