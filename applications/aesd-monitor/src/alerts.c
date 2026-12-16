#include "alerts.h"
#include "monitor.h"
#include "database.h"

#include <stdio.h>
#include <time.h>

#define ALERT_LOGFILE "aesd-alerts.log"

/*
 * Alert State Variables
 *
 * Prevent duplicate alerts while a condition
 * remains active.
 */

static int cpu_alert_active = 0;
static int memory_alert_active = 0;
static int disk_alert_active = 0;
static int load_alert_active = 0;


/*
 * Write Alert
 *
 * Records alerts in:
 *
 * 1. Text log file
 * 2. SQLite database
 *
 * Both destinations receive the same timestamp.
 */

static void write_alert(
    const char *alert_type,
    const char *severity,
    const char *source,
    const char *message)
{
    FILE *fp;

    time_t current_time;
    struct tm time_info;

    char timestamp[64];

    int result;

    current_time = time(NULL);

    if (current_time == (time_t)-1)
    {
        fprintf(stderr,
                "Failed to obtain alert timestamp\n");
        return;
    }

    if (localtime_r(
            &current_time,
            &time_info) == NULL)
    {
        fprintf(stderr,
                "Failed to convert alert timestamp\n");
        return;
    }

    if (strftime(
            timestamp,
            sizeof(timestamp),
            "%Y-%m-%d %H:%M:%S",
            &time_info) == 0)
    {
        fprintf(stderr,
                "Failed to format alert timestamp\n");
        return;
    }

    /*
     * Write alert to text logfile.
     */

    fp = fopen(ALERT_LOGFILE, "a");

    if (fp != NULL)
    {
        fprintf(fp,
                "%s [%s] %s: %s\n",
                timestamp,
                severity,
                alert_type,
                message);

        fclose(fp);
    }
    else
    {
        fprintf(stderr,
                "Failed to open alert logfile\n");
    }

    /*
     * Insert alert into SQLite.
     */

    result = database_insert_alert(
        timestamp,
        alert_type,
        severity,
        source,
        message);

    if (result != 0)
    {
        fprintf(stderr,
                "Failed to store alert in SQLite: %s\n",
                alert_type);
    }
}


/*
 * Check System Alerts
 *
 * Detect threshold crossings and recovery.
 */

int check_alerts(void)
{
    double cpu;
    double memory;
    double disk;
    double load;

    char message[128];

    cpu = get_cpu_usage();

    memory = get_memory_usage_percent();

    disk = get_disk_usage_percent();

    load = get_load_average();


    /*
     * CPU Alert
     */

    if ((cpu > CPU_THRESHOLD) &&
        (cpu_alert_active == 0))
    {
        snprintf(
            message,
            sizeof(message),
            "CPU threshold exceeded "
            "(Current=%.2f Threshold=%.2f)",
            cpu,
            CPU_THRESHOLD);

        write_alert(
            "CPU_HIGH",
            "WARNING",
            "cpu_monitor",
            message);

        cpu_alert_active = 1;
    }

    if ((cpu <= CPU_THRESHOLD) &&
        (cpu_alert_active == 1))
    {
        snprintf(
            message,
            sizeof(message),
            "CPU utilization returned to normal "
            "(Current=%.2f Threshold=%.2f)",
            cpu,
            CPU_THRESHOLD);

        write_alert(
            "CPU_NORMAL",
            "INFO",
            "cpu_monitor",
            message);

        cpu_alert_active = 0;
    }


    /*
     * Memory Alert
     */

    if ((memory > MEMORY_THRESHOLD) &&
        (memory_alert_active == 0))
    {
        snprintf(
            message,
            sizeof(message),
            "Memory threshold exceeded "
            "(Current=%.2f Threshold=%.2f)",
            memory,
            MEMORY_THRESHOLD);

        write_alert(
            "MEMORY_HIGH",
            "WARNING",
            "memory_monitor",
            message);

        memory_alert_active = 1;
    }

    if ((memory <= MEMORY_THRESHOLD) &&
        (memory_alert_active == 1))
    {
        snprintf(
            message,
            sizeof(message),
            "Memory utilization returned to normal "
            "(Current=%.2f Threshold=%.2f)",
            memory,
            MEMORY_THRESHOLD);

        write_alert(
            "MEMORY_NORMAL",
            "INFO",
            "memory_monitor",
            message);

        memory_alert_active = 0;
    }


    /*
     * Disk Alert
     */

    if ((disk > DISK_THRESHOLD) &&
        (disk_alert_active == 0))
    {
        snprintf(
            message,
            sizeof(message),
            "Disk threshold exceeded "
            "(Current=%.2f Threshold=%.2f)",
            disk,
            DISK_THRESHOLD);

        write_alert(
            "DISK_HIGH",
            "WARNING",
            "disk_monitor",
            message);

        disk_alert_active = 1;
    }

    if ((disk <= DISK_THRESHOLD) &&
        (disk_alert_active == 1))
    {
        snprintf(
            message,
            sizeof(message),
            "Disk utilization returned to normal "
            "(Current=%.2f Threshold=%.2f)",
            disk,
            DISK_THRESHOLD);

        write_alert(
            "DISK_NORMAL",
            "INFO",
            "disk_monitor",
            message);

        disk_alert_active = 0;
    }


    /*
     * System Load Alert
     */

    if ((load > LOAD_THRESHOLD) &&
        (load_alert_active == 0))
    {
        snprintf(
            message,
            sizeof(message),
            "Load average threshold exceeded "
            "(Current=%.2f Threshold=%.2f)",
            load,
            LOAD_THRESHOLD);

        write_alert(
            "LOAD_HIGH",
            "WARNING",
            "load_monitor",
            message);

        load_alert_active = 1;
    }

    if ((load <= LOAD_THRESHOLD) &&
        (load_alert_active == 1))
    {
        snprintf(
            message,
            sizeof(message),
            "Load average returned to normal "
            "(Current=%.2f Threshold=%.2f)",
            load,
            LOAD_THRESHOLD);

        write_alert(
            "LOAD_NORMAL",
            "INFO",
            "load_monitor",
            message);

        load_alert_active = 0;
    }

    return 0;
}


/*
 * Alert Status Functions
 */

int cpu_alert_is_active(void)
{
    return cpu_alert_active;
}

int memory_alert_is_active(void)
{
    return memory_alert_active;
}

int disk_alert_is_active(void)
{
    return disk_alert_active;
}

int load_alert_is_active(void)
{
    return load_alert_active;
}
