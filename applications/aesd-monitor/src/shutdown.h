#ifndef SHUTDOWN_H
#define SHUTDOWN_H

#include <stdatomic.h>
#include <stdbool.h>

/*
 * Shared application shutdown flag.
 *
 * Defined once in main.c.
 *
 * Read by worker threads.
 */
extern atomic_bool shutdown_requested;

#endif /* SHUTDOWN_H */
