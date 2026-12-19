#ifndef SECURITY_EVENT_H
#define SECURITY_EVENT_H

#include "event.h"

#include <stdint.h>

/*
 * AESD Monitor
 * Structured Security Event Model
 *
 * A security event records an observation.
 * It does not represent a detection alert.
 */

#define SECURITY_IP_SIZE        46
#define SECURITY_USERNAME_SIZE  64

typedef struct
{
    event_t base;

    /* Optional network context */
    char source_ip[SECURITY_IP_SIZE];
    char destination_ip[SECURITY_IP_SIZE];

    uint16_t source_port;
    uint16_t destination_port;

    int has_source_port;
    int has_destination_port;

    /* Optional identity context */
    char username[SECURITY_USERNAME_SIZE];

} security_event_t;

/*
 * Initialize a security event.
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid argument
 */
int security_event_init(
    security_event_t *event);

/*
 * Validate a populated security event.
 *
 * Returns:
 *  0 = Valid
 * -1 = Invalid
 */
int security_event_validate(
    const security_event_t *event);

#endif /* SECURITY_EVENT_H */
