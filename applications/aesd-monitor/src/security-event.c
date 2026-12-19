/*
 * AESD Monitor
 * Security Event Initialization
 * and Validation
 */

#include "security-event.h"

#include <arpa/inet.h>
#include <stddef.h>
#include <string.h>

/*
 * Check that a fixed-size string
 * contains a null terminator.
 */
static int string_is_terminated(
    const char *value,
    size_t capacity)
{
    return value != NULL &&
           memchr(value, '\0', capacity) != NULL;
}

/*
 * Validate an optional IP address.
 *
 * Empty string = not supplied.
 * Nonempty string = valid IPv4 or IPv6.
 */
static int ip_address_is_valid(
    const char *address,
    size_t capacity)
{
    struct in_addr ipv4;
    struct in6_addr ipv6;

    if (!string_is_terminated(address, capacity))
    {
        return 0;
    }

    if (address[0] == '\0')
    {
        return 1;
    }

    if (inet_pton(AF_INET, address, &ipv4) == 1)
    {
        return 1;
    }

    if (inet_pton(AF_INET6, address, &ipv6) == 1)
    {
        return 1;
    }

    return 0;
}

/*
 * Initialize Security Event
 *
 * The caller owns the structure.
 */
int security_event_init(
    security_event_t *event)
{
    if (event == NULL)
    {
        return -1;
    }

    memset(event, 0, sizeof(*event));

    if (event_init(&event->base) != 0)
    {
        return -1;
    }

    event->base.category = EVENT_SECURITY;

    return 0;
}

/*
 * Validate Security Event
 */
int security_event_validate(
    const security_event_t *event)
{
    if (event == NULL)
    {
        return -1;
    }

    /*
     * Validate common event fields.
     */
    if (event_validate(&event->base) != 0)
    {
        return -1;
    }

    if (event->base.category != EVENT_SECURITY)
    {
        return -1;
    }

    /*
     * Validate optional network context.
     */
    if (!ip_address_is_valid(
            event->source_ip,
            sizeof(event->source_ip)))
    {
        return -1;
    }

    if (!ip_address_is_valid(
            event->destination_ip,
            sizeof(event->destination_ip)))
    {
        return -1;
    }

    /*
     * Validate optional username.
     */
    if (!string_is_terminated(
            event->username,
            sizeof(event->username)))
    {
        return -1;
    }

    /*
     * Validate port presence flags.
     */
    if ((event->has_source_port != 0 &&
         event->has_source_port != 1) ||
        (event->has_destination_port != 0 &&
         event->has_destination_port != 1))
    {
        return -1;
    }

    return 0;
}
