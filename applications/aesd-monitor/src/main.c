#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "database.h"
#include "rest_api.h"
#include "network.h"
#include "alerts.h"
#include "logger.h"
#include "monitor_thread.h"
#include "server.h"
#include "shutdown.h"
#include "config.h"

/*
 * Application Shutdown State
 *
 * Shared with all worker threads.
 *
 * false = Application running
 * true  = Shutdown requested
 *
 * Defined exactly once in main.c.
 */
atomic_bool shutdown_requested = ATOMIC_VAR_INIT(false);


/*
 * Signal Monitoring Thread
 *
 * Waits for:
 *
 * SIGINT  - Ctrl+C
 * SIGTERM - Termination request
 *
 * Signals are blocked in main before
 * creating worker threads.
 *
 * This thread receives them synchronously
 * and updates the shared shutdown flag.
 */
static void *signal_monitor_thread(void *arg)
{
    const sigset_t *signal_set = arg;

    /*
     * One-second timeout allows this thread
     * to detect shutdown requested elsewhere.
     */
    const struct timespec timeout = {
        .tv_sec = 1,
        .tv_nsec = 0
    };

    while (!atomic_load(&shutdown_requested))
    {
        int signal_number = sigtimedwait(
            signal_set,
            NULL,
            &timeout);

        if (signal_number == SIGINT ||
            signal_number == SIGTERM)
        {
            printf(
                "\nShutdown signal received: %d\n",
                signal_number);

            atomic_store(
                &shutdown_requested,
                true);

            break;
        }

        if (signal_number < 0)
        {
            /*
             * Timeout or interrupted wait.
             * Continue checking shutdown.
             */
            if (errno == EAGAIN ||
                errno == EINTR)
            {
                continue;
            }

            perror("sigtimedwait");

            atomic_store(
                &shutdown_requested,
                true);

            break;
        }
    }

    printf("Signal monitoring thread exiting\n");

    return NULL;
}


/*
 * Application Entry Point
 */
int main(void)
{
    pthread_t monitor_thread;
    pthread_t rest_thread;
    pthread_t signal_thread;

    sigset_t signal_set;

    char ip[64] = {0};
    char status[32] = {0};

    const char *interface;

    int result;
    int server_status;

    monitor_config_t config;

    printf("aesd-monitor starting\n");

    /*
 * Load Application Configuration
 *
 * Configuration is validated before
 * initializing application services.
 */
    if (config_load("config.ini", &config) != 0)
    {
        fprintf(
            stderr,
            "Failed to load application configuration\n");

        return EXIT_FAILURE;
    }

    /*
     * Configure termination signals.
     *
     * Block SIGINT and SIGTERM before
     * starting any worker threads.
     *
     * Worker threads inherit this mask.
     */
    sigemptyset(&signal_set);

    sigaddset(
        &signal_set,
        SIGINT);

    sigaddset(
        &signal_set,
        SIGTERM);

    result = pthread_sigmask(
        SIG_BLOCK,
        &signal_set,
        NULL);

    if (result != 0)
    {
        fprintf(
            stderr,
            "Failed to configure signal mask: %s\n",
            strerror(result));

        return EXIT_FAILURE;
    }

    /*
     * Initialize SQLite Database
     */
    if (database_init() != 0)
    {
        fprintf(
            stderr,
            "Database initialization failed\n");

        return EXIT_FAILURE;
    }

    /*
     * Determine Primary Network Interface
     */
    interface = get_primary_interface();

    if (interface == NULL)
    {
        fprintf(
            stderr,
            "Failed to determine primary network interface\n");

        database_close();

        return EXIT_FAILURE;
    }

    printf(
        "Using interface: %s\n",
        interface);

    /*
     * Retrieve network information.
     */
    get_ip_address(
        interface,
        ip,
        sizeof(ip));

    get_interface_status(
        interface,
        status,
        sizeof(status));

    /*
     * Optional network diagnostics.
     *
     * Uncomment during testing.
     */

    // printf("Status: %s\n", status);
    // printf("IP: %s\n", ip);
    // printf("RX Bytes: %llu\n",
    //        get_rx_bytes(interface));
    // printf("TX Bytes: %llu\n",
    //        get_tx_bytes(interface));

    /*
     * Start Signal Monitoring Thread
     */
    result = pthread_create(
        &signal_thread,
        NULL,
        signal_monitor_thread,
        &signal_set);

    if (result != 0)
    {
        fprintf(
            stderr,
            "Failed to create signal thread: %s\n",
            strerror(result));

        database_close();

        return EXIT_FAILURE;
    }

    /*
     * Start Monitoring Thread
     */
    result = pthread_create(
        &monitor_thread,
        NULL,
        monitoring_thread,
        &config);

    if (result != 0)
    {
        fprintf(
            stderr,
            "Failed to create monitoring thread: %s\n",
            strerror(result));

        atomic_store(
            &shutdown_requested,
            true);

        pthread_join(
            signal_thread,
            NULL);

        database_close();

        return EXIT_FAILURE;
    }

    /*
     * Start REST API Thread
     */
    result = pthread_create(
        &rest_thread,
        NULL,
        rest_api_thread,
        NULL);

    if (result != 0)
    {
        fprintf(
            stderr,
            "Failed to create REST API thread: %s\n",
            strerror(result));

        atomic_store(
            &shutdown_requested,
            true);

        pthread_join(
            monitor_thread,
            NULL);

        pthread_join(
            signal_thread,
            NULL);

        database_close();

        return EXIT_FAILURE;
    }

    /*
     * Start TCP Server
     *
     * Runs on the main thread.
     *
     * server_run() periodically checks
     * shutdown_requested and returns
     * when shutdown is requested.
     *
     * It also waits for active TCP
     * client handlers before returning.
     */
    server_status = server_run(9000);

    /*
     * Request Shutdown
     *
     * Also handles the case where
     * server_run() returns because
     * of an operating error.
     */
    atomic_store(
        &shutdown_requested,
        true);

    printf(
        "Waiting for worker threads to exit...\n");

    /*
     * Wait for Monitoring Thread
     */
    pthread_join(
        monitor_thread,
        NULL);

    printf("Monitoring thread stopped\n");

    /*
     * Wait for REST API Thread
     */
    pthread_join(
        rest_thread,
        NULL);

    printf("REST API thread stopped\n");

    /*
     * Wait for Signal Monitoring Thread
     */
    pthread_join(
        signal_thread,
        NULL);

    printf("Signal monitoring thread stopped\n");

    /*
     * Close SQLite Database
     *
     * All application worker threads
     * have now finished.
     *
     * The TCP server has already
     * waited for its client handlers.
     */
    database_close();

    printf("SQLite database closed\n");

    /*
     * Application Shutdown Complete
     */
    printf("aesd-monitor shutting down\n");

    if (server_status != 0)
    {
        fprintf(
            stderr,
            "TCP server exited with an error\n");

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
