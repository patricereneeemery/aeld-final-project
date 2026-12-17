#ifndef CONFIG_H
#define CONFIG_H

/*
 * AESD Monitor Configuration
 *
 * Contains monitoring thresholds
 * and the monitoring interval.
 *
 * Loaded once during application startup.
 */

typedef struct
{
    /*
     * CPU utilization threshold (%)
     */
    double cpu_threshold;

    /*
     * Memory utilization threshold (%)
     */
    double memory_threshold;

    /*
     * Disk utilization threshold (%)
     */
    double disk_threshold;

    /*
     * System load average threshold
     */
    double load_threshold;

    /*
     * Monitoring interval in seconds
     */
    int monitor_interval_seconds;

} monitor_config_t;


/*
 * Load configuration from a file.
 *
 * Returns:
 *  0 = Success
 * -1 = Failure
 */
int config_load(
    const char *filename,
    monitor_config_t *config);

#endif /* CONFIG_H */
