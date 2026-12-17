#include "monitor_thread.h"

#include "alerts.h"
#include "logger.h"
#include "shutdown.h"

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

/*
 * Monitoring Thread
 *
 * Responsibilities:
 *
 * 1. Collect system metrics.
 * 2. Check system alert thresholds.
 * 3. Repeat monitoring every 60 seconds.
 * 4. Exit when application shutdown is requested.
 */

void *monitoring_thread(void *arg)
{
    (void)arg;

    printf("Monitoring thread started\n");

    while (!atomic_load(&shutdown_requested))
    {
        /*
         * Collect system metrics.
         */
        log_metrics();

        /*
         * Check monitoring thresholds.
         *
         * Alerts are written to:
         *
         * - aesd-alerts.log
         * - SQLite alerts.db
         */
        check_alerts();

        /*
         * Wait approximately 60 seconds.
         *
         * Check the shutdown flag every second
         * so the thread can terminate promptly.
         */
        for (int seconds = 0; seconds < 60; seconds++)
        {
            if (atomic_load(&shutdown_requested))
            {
                break;
            }

            sleep(1);
        }
    }

    printf("Monitoring thread shutting down\n");

    return NULL;
}
