#ifndef ALERTS_H
#define ALERTS_H

#include "config.h"

/*
 * AESD Monitor Alert Management
 *
 * Monitoring thresholds are loaded
 * from config.ini using config_load().
 */

/*
 * Evaluate system metrics against
 * configured monitoring thresholds.
 */
int check_alerts(const monitor_config_t *config);

/*
 * Query active alert states.
 */
int cpu_alert_is_active(void);
int memory_alert_is_active(void);
int disk_alert_is_active(void);
int load_alert_is_active(void);

#endif /* ALERTS_H */
