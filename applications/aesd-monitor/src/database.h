#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

int database_init(void);
void database_close(void);

#endif /* DATABASE_H */
