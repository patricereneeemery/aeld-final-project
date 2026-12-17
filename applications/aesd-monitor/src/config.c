#include "config.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CONFIG_LINE_SIZE 256

#define CPU_FLAG      (1U << 0)
#define MEMORY_FLAG   (1U << 1)
#define DISK_FLAG     (1U << 2)
#define LOAD_FLAG     (1U << 3)
#define INTERVAL_FLAG (1U << 4)

#define ALL_FLAGS \
    (CPU_FLAG | MEMORY_FLAG | DISK_FLAG | \
     LOAD_FLAG | INTERVAL_FLAG)

/*
 * Remove leading and trailing whitespace.
 */
static char *trim(char *text)
{
    while (isspace((unsigned char)*text))
    {
        text++;
    }

    char *end = text + strlen(text);

    while (end > text &&
           isspace((unsigned char)end[-1]))
    {
        end--;
    }

    *end = '\0';

    return text;
}


/*
 * Parse and validate a floating-point value.
 */
static int parse_double(
    const char *text,
    double minimum,
    double maximum,
    double *result)
{
    char *end = NULL;

    errno = 0;

    double value = strtod(text, &end);

    if (end == text ||
        *end != '\0' ||
        errno == ERANGE ||
        !isfinite(value) ||
        value < minimum ||
        value > maximum)
    {
        return -1;
    }

    *result = value;

    return 0;
}


/*
 * Parse and validate the monitoring interval.
 */
static int parse_interval(
    const char *text,
    int *result)
{
    char *end = NULL;

    errno = 0;

    long value = strtol(text, &end, 10);

    if (end == text ||
        *end != '\0' ||
        errno == ERANGE ||
        value < 1 ||
        value > 86400)
    {
        return -1;
    }

    *result = (int)value;

    return 0;
}


/*
 * Load AESD Monitor configuration.
 *
 * Supported sections:
 *
 * [monitoring]
 * cpu_threshold
 * memory_threshold
 * disk_threshold
 * load_threshold
 *
 * [interval]
 * monitor_seconds
 *
 * Returns:
 *  0 = Success
 * -1 = Failure
 */
int config_load(
    const char *filename,
    monitor_config_t *config)
{
    FILE *fp;

    char buffer[CONFIG_LINE_SIZE];

    monitor_config_t parsed = {0};

    unsigned int seen = 0;

    unsigned int line_number = 0;

    /*
     * 0 = No section
     * 1 = Monitoring section
     * 2 = Interval section
     */
    int section = 0;

    if (filename == NULL || config == NULL)
    {
        fprintf(stderr,
                "config_load: invalid arguments\n");

        return -1;
    }

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        perror("config_load: fopen");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        line_number++;

        /*
         * Reject lines exceeding the buffer.
         */
        if (strchr(buffer, '\n') == NULL &&
            !feof(fp))
        {
            fprintf(stderr,
                    "Configuration line %u is too long\n",
                    line_number);

            fclose(fp);
            return -1;
        }

        char *line = trim(buffer);

        /*
         * Ignore empty lines and comments.
         */
        if (*line == '\0' ||
            *line == '#' ||
            *line == ';')
        {
            continue;
        }

        /*
         * Process section declarations.
         */
        if (*line == '[')
        {
            if (strcmp(line, "[monitoring]") == 0)
            {
                section = 1;
            }
            else if (strcmp(line, "[interval]") == 0)
            {
                section = 2;
            }
            else
            {
                fprintf(stderr,
                        "Unknown configuration section "
                        "at line %u\n",
                        line_number);

                fclose(fp);
                return -1;
            }

            continue;
        }

        /*
         * Split key=value.
         */
        char *separator = strchr(line, '=');

        if (separator == NULL)
        {
            fprintf(stderr,
                    "Invalid configuration syntax "
                    "at line %u\n",
                    line_number);

            fclose(fp);
            return -1;
        }

        *separator = '\0';

        char *key = trim(line);
        char *value = trim(separator + 1);

        unsigned int flag = 0;
        int valid = -1;

        /*
         * Monitoring thresholds.
         */
        if (section == 1)
        {
            if (strcmp(key, "cpu_threshold") == 0)
            {
                flag = CPU_FLAG;

                valid = parse_double(
                    value, 0.0, 100.0,
                    &parsed.cpu_threshold);
            }
            else if (strcmp(key, "memory_threshold") == 0)
            {
                flag = MEMORY_FLAG;

                valid = parse_double(
                    value, 0.0, 100.0,
                    &parsed.memory_threshold);
            }
            else if (strcmp(key, "disk_threshold") == 0)
            {
                flag = DISK_FLAG;

                valid = parse_double(
                    value, 0.0, 100.0,
                    &parsed.disk_threshold);
            }
            else if (strcmp(key, "load_threshold") == 0)
            {
                flag = LOAD_FLAG;

                valid = parse_double(
                    value, 0.0, 1000.0,
                    &parsed.load_threshold);
            }
        }

        /*
         * Monitoring interval.
         */
        else if (section == 2)
        {
            if (strcmp(key, "monitor_seconds") == 0)
            {
                flag = INTERVAL_FLAG;

                valid = parse_interval(
                    value,
                    &parsed.monitor_interval_seconds);
            }
        }

        /*
         * Reject unknown, duplicate,
         * or invalid settings.
         */
        if (flag == 0 ||
            (seen & flag) != 0 ||
            valid != 0)
        {
            fprintf(stderr,
                    "Invalid or duplicate configuration "
                    "setting at line %u: %s\n",
                    line_number,
                    key);

            fclose(fp);
            return -1;
        }

        seen |= flag;
    }

    /*
     * Check file reading errors.
     */
    if (ferror(fp))
    {
        perror("config_load: reading configuration");

        fclose(fp);
        return -1;
    }

    fclose(fp);

    /*
     * Require all five configuration values.
     */
    if (seen != ALL_FLAGS)
    {
        fprintf(stderr,
                "Configuration file is missing "
                "required settings\n");

        return -1;
    }

    /*
     * Publish the validated configuration.
     *
     * The caller's configuration remains
     * unchanged if loading fails.
     */
    *config = parsed;

    printf("Configuration loaded successfully: %s\n",
           filename);

    return 0;
}
