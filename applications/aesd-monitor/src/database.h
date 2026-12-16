#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

/*
 * Initialize database connection and create schema.
 *
 * Returns:
 *   0 on success
 *  -1 on failure
 */
int database_init(void);

/*
 * Insert alert record.
 *
 * Returns:
 *   0 on success
 *  -1 on failure
 */
int database_insert_alert(
    const char *timestamp,
    const char *alert_type,
    const char *severity,
    const char *source,
    const char *message
);

/*
 * Close database connection.
 */
void database_close(void);

#endif /* DATABASE_H */
