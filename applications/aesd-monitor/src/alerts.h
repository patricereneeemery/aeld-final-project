#ifndef ALERTS_H
#define ALERTS_H

#define CPU_THRESHOLD      0.1
#define MEMORY_THRESHOLD   0.1
#define DISK_THRESHOLD     0.1
#define LOAD_THRESHOLD 	   0.1

int load_alert_is_active(void);
int check_alerts(void);

int cpu_alert_is_active(void);
int memory_alert_is_active(void);
int disk_alert_is_active(void);

#endif
