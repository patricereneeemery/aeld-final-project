#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#include "database.h"
#include "rest_api.h"
#include "network.h"
#include "alerts.h"
#include "logger.h"
#include "monitor_thread.h"
#include "server.h"
#include "shutdown.h"

/*
 * Application Shutdown State
 *
 * Shared with worker threads through shutdown.h.
 *
 * false = Application running
 * true  = Shutdown requested
 */
atomic_bool shutdown_requested = ATOMIC_VAR_INIT(false);


int main(void)
{
    pthread_t monitor_thread;
    pthread_t rest_thread;

    char ip[64];
    char status[32];

    const char *interface;

    printf("aesd-monitor starting\n");

    /*
     * Initialize SQLite Database
     */
    if (database_init() != 0)
    {
        fprintf(stderr,
                "Database initialization failed\n");

        return EXIT_FAILURE;
    }

    /*
     * Determine Primary Network Interface
     */
    interface = get_primary_interface();

    if (interface == NULL)
    {
        fprintf(stderr,
                "Failed to determine primary network interface\n");

        database_close();

        return EXIT_FAILURE;
    }

    printf("Using interface: %s\n",
           interface);

    get_ip_address(
        interface,
        ip,
        sizeof(ip));

    get_interface_status(
        interface,
        status,
        sizeof(status));

    /*
     * Network Monitoring Validation
     *
     * Uncomment during testing to verify:
     *
     * - Interface Status
     * - IP Address Detection
     * - RX Statistics
     * - TX Statistics
     */

    // printf("Status: %s\n", status);
    // printf("IP: %s\n", ip);
    // printf("RX Bytes: %llu\n",
    //        get_rx_bytes(interface));
    // printf("TX Bytes: %llu\n",
    //        get_tx_bytes(interface));

    /*
     * Start Monitoring Thread
     */
    if (pthread_create(
            &monitor_thread,
            NULL,
            monitoring_thread,
            NULL) != 0)
    {
        fprintf(stderr,
                "Failed to create monitoring thread\n");

        database_close();

        return EXIT_FAILURE;
    }

    /*
     * Start REST API Thread
     */
    if (pthread_create(
            &rest_thread,
            NULL,
            rest_api_thread,
            NULL) != 0)
    {
        fprintf(stderr,
                "Failed to create REST API thread\n");

        /*
         * Notify worker threads that
         * application shutdown is requested.
         */
        atomic_store(&shutdown_requested, true);

        /*
         * Wait for monitoring thread to exit.
         */
        pthread_join(monitor_thread, NULL);

        /*
         * Close SQLite after monitoring stops.
         */
        database_close();

        return EXIT_FAILURE;
    }

    /*
     * Start Socket Server
     */
    int server_status = server_run(9000);

    /*
     * Request Application Shutdown
     *
     * This executes when server_run() returns.
     */
    atomic_store(&shutdown_requested, true);

    /*
     * Wait for Monitoring Thread
     */
    pthread_join(monitor_thread, NULL);

    /*
     * Wait for REST API Thread
     *
     * REST API must also support cooperative
     * shutdown for this join to complete.
     */
    pthread_join(rest_thread, NULL);

    /*
     * Close SQLite Database
     *
     * Database must remain open until
     * worker threads have terminated.
     */
    database_close();

    printf("aesd-monitor shutting down\n");

    return server_status;
}
