#include <stdio.h>
#include <sqlite3.h>

#include "database.h"

static sqlite3 *g_database = NULL;

int database_init(void)
{
    const char *create_table_sql =
        "CREATE TABLE IF NOT EXISTS alerts ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "timestamp TEXT NOT NULL,"
        "severity TEXT NOT NULL,"
        "source TEXT NOT NULL,"
        "message TEXT NOT NULL"
        ");";

    char *errmsg = NULL;

    if (sqlite3_open("alerts.db", &g_database) != SQLITE_OK)
    {
        fprintf(stderr,
                "ERROR: Failed to open database: %s\n",
                sqlite3_errmsg(g_database));

        return -1;
    }

    if (sqlite3_exec(g_database,
                     create_table_sql,
                     NULL,
                     NULL,
                     &errmsg) != SQLITE_OK)
    {
        fprintf(stderr,
                "ERROR: Failed to create alerts table: %s\n",
                errmsg);

        sqlite3_free(errmsg);
        sqlite3_close(g_database);
        g_database = NULL;

        return -1;
    }

    printf("Database initialized successfully\n");

    return 0;
}

void database_close(void)
{
    if (g_database != NULL)
    {
        sqlite3_close(g_database);
        g_database = NULL;

        printf("Database closed\n");
    }
}
