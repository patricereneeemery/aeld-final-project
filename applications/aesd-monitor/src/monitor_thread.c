#include "monitor_thread.h"
#include "config.h"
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
    const monitor_config_t *config =
        (const monitor_config_t *)arg;

    if (config == NULL)
    {
        fprintf(stderr,
                "Monitoring thread: configuration is NULL\n");

        return NULL;
    }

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
        check_alerts(config);

        /*
         * Wait approximately interval seconds.
         *
         * Check the shutdown flag every interval
         * so the thread can terminate promptly.
         */
        for (int seconds = 0; seconds < config->monitor_interval_seconds; seconds++)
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
