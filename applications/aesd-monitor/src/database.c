#include "database.h"

#include <stdio.h>
#include <string.h>

static sqlite3 *database = NULL;

static const char *CREATE_ALERTS_TABLE_SQL =
    "CREATE TABLE IF NOT EXISTS alerts ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "timestamp TEXT NOT NULL,"
    "alert_type TEXT NOT NULL,"
    "severity TEXT NOT NULL,"
    "source TEXT NOT NULL,"
    "message TEXT NOT NULL"
    ");";

int database_init(void)
{
    char *errmsg = NULL;

    if (sqlite3_open("alerts.db", &database) != SQLITE_OK)
    {
        fprintf(stderr,
                "database_init: failed to open database: %s\n",
                sqlite3_errmsg(database));

        if (database != NULL)
        {
            sqlite3_close(database);
            database = NULL;
        }

        return -1;
    }

    if (sqlite3_exec(
            database,
            CREATE_ALERTS_TABLE_SQL,
            NULL,
            NULL,
            &errmsg) != SQLITE_OK)
    {
        fprintf(stderr,
                "database_init: failed to create alerts table: %s\n",
                errmsg);

        sqlite3_free(errmsg);

        sqlite3_close(database);
        database = NULL;

        return -1;
    }

    printf("SQLite database initialized\n");

    return 0;
}

int database_insert_alert(
    const char *timestamp,
    const char *alert_type,
    const char *severity,
    const char *source,
    const char *message)
{
    sqlite3_stmt *stmt = NULL;

    const char *sql =
        "INSERT INTO alerts "
        "(timestamp, alert_type, severity, source, message) "
        "VALUES (?, ?, ?, ?, ?);";

    if (database == NULL)
    {
        fprintf(stderr,
                "database_insert_alert: database not initialized\n");
        return -1;
    }

    if (sqlite3_prepare_v2(
            database,
            sql,
            -1,
            &stmt,
            NULL) != SQLITE_OK)
    {
        fprintf(stderr,
                "database_insert_alert: prepare failed: %s\n",
                sqlite3_errmsg(database));

        return -1;
    }

    sqlite3_bind_text(
        stmt,
        1,
        timestamp,
        -1,
        SQLITE_TRANSIENT);

    sqlite3_bind_text(
        stmt,
        2,
        alert_type,
        -1,
        SQLITE_TRANSIENT);

    sqlite3_bind_text(
        stmt,
        3,
        severity,
        -1,
        SQLITE_TRANSIENT);

    sqlite3_bind_text(
        stmt,
        4,
        source,
        -1,
        SQLITE_TRANSIENT);

    sqlite3_bind_text(
        stmt,
        5,
        message,
        -1,
        SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr,
                "database_insert_alert: insert failed: %s\n",
                sqlite3_errmsg(database));

        sqlite3_finalize(stmt);
        return -1;
    }

    sqlite3_finalize(stmt);

    return 0;
}

void database_close(void)
{
    if (database != NULL)
    {
        sqlite3_close(database);
        database = NULL;

        printf("SQLite database closed\n");
    }
}
