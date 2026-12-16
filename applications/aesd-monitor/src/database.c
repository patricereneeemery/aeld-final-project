#include "database.h"

#include <stdio.h>
#include <string.h>

static sqlite3 *g_db = NULL;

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

    if (sqlite3_open("alerts.db", &g_db) != SQLITE_OK)
    {
        fprintf(stderr,
                "database_init: failed to open database: %s\n",
                sqlite3_errmsg(g_db));

        if (g_db != NULL)
        {
            sqlite3_close(g_db);
            g_db = NULL;
        }

        return -1;
    }

    if (sqlite3_exec(
            g_db,
            CREATE_ALERTS_TABLE_SQL,
            NULL,
            NULL,
            &errmsg) != SQLITE_OK)
    {
        fprintf(stderr,
                "database_init: failed to create alerts table: %s\n",
                errmsg);

        sqlite3_free(errmsg);

        sqlite3_close(g_db);
        g_db = NULL;

        return -1;
    }

    printf("SQLite database initialized\n");

    return 0;
}


int database_insert_alert(
    const char *timestamp,
    const char *severity,
    const char *source,
    const char *message)
{

    printf("INSERT FUNCTION CALLED\n");

    sqlite3_stmt *stmt = NULL;

    const char *sql =
        "INSERT INTO alerts "
        "(timestamp, severity, source, message) "
        "VALUES (?, ?, ?, ?);";

    if (g_database == NULL)
    {
        fprintf(stderr,
                "ERROR: Database not initialized\n");

        return -1;
    }

    if (sqlite3_prepare_v2(
            g_database,
            sql,
            -1,
            &stmt,
            NULL) != SQLITE_OK)
    {
        fprintf(stderr,
                "ERROR: Failed to prepare statement: %s\n",
                sqlite3_errmsg(g_database));

        return -1;
    }

    sqlite3_bind_text(stmt,
                      1,
                      timestamp,
                      -1,
                      SQLITE_TRANSIENT);

    sqlite3_bind_text(stmt,
                      2,
                      severity,
                      -1,
                      SQLITE_TRANSIENT);

    sqlite3_bind_text(stmt,
                      3,
                      source,
                      -1,
                      SQLITE_TRANSIENT);

    sqlite3_bind_text(stmt,
                      4,
                      message,
                      -1,
                      SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr,
                "ERROR: Failed to insert alert: %s\n",
                sqlite3_errmsg(g_database));

        sqlite3_finalize(stmt);
        stmt = NULL;

        return -1;
    }

    sqlite3_finalize(stmt);
    stmt = NULL;
    
    printf("INSERT SUCCESSFUL\n");
    return 0;
}


void database_close(void)
{
    if (g_db != NULL)
    {
        sqlite3_close(g_db);
        g_db = NULL;

        printf("SQLite database closed\n");
    }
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

    if (g_db == NULL)
    {
        fprintf(stderr,
                "database_insert_alert: database not initialized\n");
        return -1;
    }

    if (sqlite3_prepare_v2(
            g_db,
            sql,
            -1,
            &stmt,
            NULL) != SQLITE_OK)
    {
        fprintf(stderr,
                "database_insert_alert: prepare failed: %s\n",
                sqlite3_errmsg(g_db));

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
                sqlite3_errmsg(g_db));

        sqlite3_finalize(stmt);
        return -1;
    }

    sqlite3_finalize(stmt);

    return 0;
}
