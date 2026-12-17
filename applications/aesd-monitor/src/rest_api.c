#include "rest_api.h"
#include "monitor.h"
#include "network.h"
#include "alerts.h"
#include "shutdown.h"

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define REST_PORT 8080
#define BUFFER_SIZE 4096
#define ALERT_BUFFER_SIZE 4096
#define POLL_TIMEOUT_MS 1000
#define CLIENT_TIMEOUT_SECONDS 1

/*
 * Send all bytes to a connected client.
 *
 * MSG_NOSIGNAL prevents SIGPIPE when
 * a client disconnects unexpectedly.
 */
static int send_all(
    int client_fd,
    const void *data,
    size_t length)
{
    const char *buffer = data;
    size_t total_sent = 0;

    while (total_sent < length)
    {
        ssize_t sent = send(
            client_fd,
            buffer + total_sent,
            length - total_sent,
            MSG_NOSIGNAL);

        if (sent < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            return -1;
        }

        if (sent == 0)
        {
            return -1;
        }

        total_sent += (size_t)sent;
    }

    return 0;
}


/*
 * Send HTTP response with appropriate headers.
 */
static void send_http_response(
    int client_fd,
    const char *status,
    const char *content_type,
    const void *body,
    size_t body_length)
{
    char header[512];

    int length = snprintf(
        header,
        sizeof(header),
        "HTTP/1.1 %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n",
        status,
        content_type,
        body_length);

    if (length < 0 ||
        (size_t)length >= sizeof(header))
    {
        return;
    }

    if (send_all(
            client_fd,
            header,
            (size_t)length) != 0)
    {
        return;
    }

    if (body_length > 0)
    {
        send_all(
            client_fd,
            body,
            body_length);
    }
}


/*
 * Send JSON response.
 */
static void send_json_response(
    int client_fd,
    const char *json)
{
    send_http_response(
        client_fd,
        "200 OK",
        "application/json",
        json,
        strlen(json));
}


/*
 * Escape text for JSON strings.
 *
 * Returns:
 *  0 = Success
 * -1 = Output buffer too small
 */
static int escape_json(
    const char *source,
    char *destination,
    size_t size)
{
    size_t used = 0;

    if (size == 0)
    {
        return -1;
    }

    for (size_t i = 0; source[i] != '\0'; i++)
    {
        unsigned char c =
            (unsigned char)source[i];

        char encoded[7];
        size_t length;

        if (c == '"' || c == '\\')
        {
            encoded[0] = '\\';
            encoded[1] = (char)c;
            length = 2;
        }
        else if (c < 0x20)
        {
            snprintf(
                encoded,
                sizeof(encoded),
                "\\u%04x",
                (unsigned int)c);

            length = 6;
        }
        else
        {
            encoded[0] = (char)c;
            length = 1;
        }

        if (length >= size - used)
        {
            return -1;
        }

        memcpy(
            destination + used,
            encoded,
            length);

        used += length;
    }

    destination[used] = '\0';

    return 0;
}


/*
 * GET /api/system
 *
 * Return system information and metrics.
 */
static void send_system_response(
    int client_fd)
{
    char hostname[64] = {0};
    char escaped_hostname[384];
    char response[4096];

    get_hostname_value(
        hostname,
        sizeof(hostname));

    if (escape_json(
            hostname,
            escaped_hostname,
            sizeof(escaped_hostname)) != 0)
    {
        return;
    }

    int length = snprintf(
        response,
        sizeof(response),
        "{"
        "\"system\":{"
        "\"hostname\":\"%s\""
        "},"
        "\"metrics\":{"
        "\"cpu\":%.2f,"
        "\"memory\":%.2f,"
        "\"disk\":%.2f,"
        "\"load\":%.2f,"
        "\"uptime\":%d"
        "}"
        "}",
        escaped_hostname,
        get_cpu_usage(),
        get_memory_usage_percent(),
        get_disk_usage_percent(),
        get_load_average(),
        get_uptime_seconds());

    if (length < 0 ||
        (size_t)length >= sizeof(response))
    {
        return;
    }

    send_json_response(
        client_fd,
        response);
}


/*
 * GET /api/network
 *
 * Monitor wlan0 and eth0 interfaces.
 */
static void send_network_response(
    int client_fd)
{
    char wlan_status[32] = {0};
    char wlan_ip[64] = {0};

    char eth_status[32] = {0};
    char eth_ip[64] = {0};

    char ws[192], wi[384];
    char es[192], ei[384];

    char response[4096];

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

    if (escape_json(wlan_status, ws, sizeof(ws)) != 0 ||
        escape_json(wlan_ip, wi, sizeof(wi)) != 0 ||
        escape_json(eth_status, es, sizeof(es)) != 0 ||
        escape_json(eth_ip, ei, sizeof(ei)) != 0)
    {
        return;
    }

    int length = snprintf(
        response,
        sizeof(response),
        "{"
        "\"network\":{"
        "\"wlan0\":{"
        "\"status\":\"%s\","
        "\"ip\":\"%s\","
        "\"rx_bytes\":%llu,"
        "\"tx_bytes\":%llu"
        "},"
        "\"eth0\":{"
        "\"status\":\"%s\","
        "\"ip\":\"%s\","
        "\"rx_bytes\":%llu,"
        "\"tx_bytes\":%llu"
        "}"
        "}"
        "}",
        ws,
        wi,
        get_rx_bytes("wlan0"),
        get_tx_bytes("wlan0"),
        es,
        ei,
        get_rx_bytes("eth0"),
        get_tx_bytes("eth0"));

    if (length < 0 ||
        (size_t)length >= sizeof(response))
    {
        return;
    }

    send_json_response(
        client_fd,
        response);
}


/*
 * GET /api/alerts
 *
 * Read alert history from aesd-alerts.log.
 *
 * This implementation preserves the
 * active alert flags and alert history.
 *
 * SQLite retrieval will be added separately.
 */
static void send_alerts_response(
    int client_fd)
{
    FILE *fp;

    char line[256];
    char escaped[1536];

    char alerts[ALERT_BUFFER_SIZE];

    size_t used;
    int first = 1;

    int length = snprintf(
        alerts,
        sizeof(alerts),
        "{"
        "\"cpu_alert\":%s,"
        "\"memory_alert\":%s,"
        "\"disk_alert\":%s,"
        "\"load_alert\":%s,"
        "\"alerts\":[",
        cpu_alert_is_active() ? "true" : "false",
        memory_alert_is_active() ? "true" : "false",
        disk_alert_is_active() ? "true" : "false",
        load_alert_is_active() ? "true" : "false");

    if (length < 0 ||
        (size_t)length >= sizeof(alerts))
    {
        return;
    }

    used = (size_t)length;

    fp = fopen(
        "aesd-alerts.log",
        "r");

    if (fp != NULL)
    {
        while (fgets(
                   line,
                   sizeof(line),
                   fp) != NULL)
        {
            size_t escaped_length;
            size_t required;

            line[strcspn(
                     line,
                     "\r\n")] = '\0';

            if (escape_json(
                    line,
                    escaped,
                    sizeof(escaped)) != 0)
            {
                continue;
            }

            escaped_length = strlen(escaped);

            /*
             * Reserve enough space for:
             *
             * Optional comma
             * Two quotation marks
             * Escaped alert text
             * Closing ]}
             * Null terminator
             */
            required =
                escaped_length +
                (first ? 0U : 1U) +
                5U;

            if (required >
                sizeof(alerts) - used)
            {
                break;
            }

            if (!first)
            {
                alerts[used++] = ',';
            }

            alerts[used++] = '"';

            memcpy(
                alerts + used,
                escaped,
                escaped_length);

            used += escaped_length;

            alerts[used++] = '"';

            first = 0;
        }

        fclose(fp);
    }

    alerts[used++] = ']';
    alerts[used++] = '}';
    alerts[used] = '\0';

    send_json_response(
        client_fd,
        alerts);
}


/*
 * Send HTTP 404 response.
 */
static void send_not_found(
    int client_fd)
{
    const char *body =
        "Endpoint Not Found\n";

    send_http_response(
        client_fd,
        "404 Not Found",
        "text/plain",
        body,
        strlen(body));
}


/*
 * Serve static dashboard files.
 */
static void send_file(
    int client_fd,
    const char *filename,
    const char *content_type)
{
    FILE *fp;
    long file_size;
    char *buffer;
    size_t bytes_read;

    fp = fopen(
        filename,
        "rb");

    if (fp == NULL)
    {
        send_not_found(client_fd);
        return;
    }

    if (fseek(fp, 0, SEEK_END) != 0)
    {
        fclose(fp);
        send_not_found(client_fd);
        return;
    }

    file_size = ftell(fp);

    if (file_size < 0)
    {
        fclose(fp);
        send_not_found(client_fd);
        return;
    }

    rewind(fp);

    if ((unsigned long long)file_size >
        (size_t)-1)
    {
        fclose(fp);
        send_not_found(client_fd);
        return;
    }

    buffer = malloc(
        file_size > 0 ?
        (size_t)file_size : 1U);

    if (buffer == NULL)
    {
        fclose(fp);
        return;
    }

    bytes_read = fread(
        buffer,
        1,
        (size_t)file_size,
        fp);

    fclose(fp);

    if (bytes_read != (size_t)file_size)
    {
        free(buffer);
        send_not_found(client_fd);
        return;
    }

    send_http_response(
        client_fd,
        "200 OK",
        content_type,
        buffer,
        bytes_read);

    free(buffer);
}


/*
 * HTTP Request Dispatcher
 *
 * Routes incoming requests to endpoints.
 */
static void handle_request(
    int client_fd,
    const char *request)
{
    char method[16];
    char path[256];

    if (sscanf(
            request,
            "%15s %255s",
            method,
            path) != 2)
    {
        send_not_found(client_fd);
        return;
    }

    if (strcmp(method, "GET") != 0)
    {
        send_not_found(client_fd);
        return;
    }

    if (strcmp(path, "/") == 0 ||
        strcmp(path, "/index.html") == 0)
    {
        send_file(
            client_fd,
            "dashboard/index.html",
            "text/html");
    }
    else if (strcmp(path, "/dashboard.js") == 0)
    {
        send_file(
            client_fd,
            "dashboard/dashboard.js",
            "application/javascript");
    }
    else if (strcmp(path, "/style.css") == 0)
    {
        send_file(
            client_fd,
            "dashboard/style.css",
            "text/css");
    }
    else if (strcmp(path, "/api/system") == 0)
    {
        send_system_response(client_fd);
    }
    else if (strcmp(path, "/api/network") == 0)
    {
        send_network_response(client_fd);
    }
    else if (strcmp(path, "/api/alerts") == 0)
    {
        send_alerts_response(client_fd);
    }
    else
    {
        send_not_found(client_fd);
    }
}


/*
 * REST API Thread
 *
 * Runs HTTP server on port 8080.
 *
 * Uses poll() to periodically check
 * whether application shutdown was requested.
 */
void *rest_api_thread(void *arg)
{
    int server_fd;
    int option = 1;
    int flags;

    struct sockaddr_in server_addr;
    struct pollfd socket_poll;

    char buffer[BUFFER_SIZE];

    (void)arg;

    /*
     * Create listening socket.
     */
    server_fd = socket(
        AF_INET,
        SOCK_STREAM,
        0);

    if (server_fd < 0)
    {
        perror("REST socket");
        return NULL;
    }

    /*
     * Allow port reuse after restart.
     */
    if (setsockopt(
            server_fd,
            SOL_SOCKET,
            SO_REUSEADDR,
            &option,
            sizeof(option)) < 0)
    {
        perror("REST setsockopt");
        close(server_fd);
        return NULL;
    }

    /*
     * Make serving socket nonblocking.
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
        perror("REST fcntl");
        close(server_fd);
        return NULL;
    }

    /*
     * Configure server address.
     */
    memset(
        &server_addr,
        0,
        sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(REST_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    /*
     * Bind listening socket.
     */
    if (bind(
            server_fd,
            (struct sockaddr *)&server_addr,
            sizeof(server_addr)) < 0)
    {
        perror("REST bind");
        close(server_fd);
        return NULL;
    }

    /*
     * Begin listening.
     */
    if (listen(server_fd, 5) < 0)
    {
        perror("REST listen");
        close(server_fd);
        return NULL;
    }

    printf(
        "REST API listening on port %d\n",
        REST_PORT);

    /*
     * Configure polling.
     */
    socket_poll.fd = server_fd;
    socket_poll.events = POLLIN;

    /*
     * Main REST server loop.
     *
     * Continue while shutdown has
     * not been requested.
     */
    while (!atomic_load(&shutdown_requested))
    {
        int poll_result;
        int client_fd;
        ssize_t bytes_received;

        struct timeval timeout;

        socket_poll.revents = 0;

        /*
         * Wait up to one second for
         * an incoming connection.
         */
        poll_result = poll(
            &socket_poll,
            1,
            POLL_TIMEOUT_MS);

        if (poll_result < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            perror("REST poll");
            break;
        }

        /*
         * Timeout:
         * Return to check shutdown flag.
         */
        if (poll_result == 0)
        {
            continue;
        }

        if (socket_poll.revents &
            (POLLERR | POLLHUP | POLLNVAL))
        {
            fprintf(
                stderr,
                "REST listening socket error\n");

            break;
        }

        if (!(socket_poll.revents & POLLIN))
        {
            continue;
        }

        if (atomic_load(&shutdown_requested))
        {
            break;
        }

        /*
         * Accept client connection.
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

            perror("REST accept");
            break;
        }

        /*
         * Set client receive and send timeouts.
         */
        timeout.tv_sec = CLIENT_TIMEOUT_SECONDS;
        timeout.tv_usec = 0;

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
            perror("REST client timeout");

            close(client_fd);
            continue;
        }

        /*
         * Receive HTTP request.
         */
        memset(
            buffer,
            0,
            sizeof(buffer));

        bytes_received = recv(
            client_fd,
            buffer,
            sizeof(buffer) - 1,
            0);

        if (bytes_received > 0)
        {
            buffer[bytes_received] = '\0';

            /*
             * Only process new requests
             * while application is running.
             */
            if (!atomic_load(&shutdown_requested))
            {
                handle_request(
                    client_fd,
                    buffer);
            }
        }
        else if (bytes_received < 0 &&
                 errno != EINTR &&
                 errno != EAGAIN &&
                 errno != EWOULDBLOCK)
        {
            perror("REST recv");
        }

        /*
         * Close client connection.
         */
        close(client_fd);
    }

    /*
     * Release listening socket.
     */
    close(server_fd);

    printf("REST API shutting down\n");

    return NULL;
}
