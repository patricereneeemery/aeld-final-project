#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#include "database.h"
#include "rest_api.h"
#include "network.h"
#include "alerts.h"
#include "logger.h"
#include "monitor_thread.h"
#include "server.h"

int main(void)
{
    pthread_t monitor_thread;
    pthread_t rest_thread;

    char ip[64];
    char status[32];

    const char *interface;

    printf("aesd-monitor starting\n");

    if (database_init() != 0)
    {
        fprintf(stderr,
                "Database initialization failed\n");
        return EXIT_FAILURE;
    }

    interface = get_primary_interface();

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

    if (pthread_create(
            &rest_thread,
            NULL,
            rest_api_thread,
            NULL) != 0)
    {
        fprintf(stderr,
                "Failed to create REST API thread\n");

        pthread_cancel(monitor_thread);
        pthread_join(monitor_thread, NULL);

        database_close();
        return EXIT_FAILURE;
    }

    int server_status = server_run(9000);

    pthread_join(monitor_thread, NULL);
    pthread_join(rest_thread, NULL);

    database_close();

    printf("aesd-monitor shutting down\n");

    return server_status;
}
