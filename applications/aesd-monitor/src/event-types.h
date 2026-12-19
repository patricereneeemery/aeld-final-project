#ifndef EVENT_TYPES_H
#define EVENT_TYPES_H

#include "event.h"

/*
 * AESD Monitor
 *
 * Unified Health and Security
 * Event Type Definitions
 *
 * Event identifiers are shared by
 * collectors, detection rules,
 * persistence, and REST interfaces.
 *
 * These constants represent event
 * types, not alerts.
 */


/*
 * System Health Events
 */

#define EVENT_TYPE_CPU_THRESHOLD \
    "CPU_THRESHOLD_EXCEEDED"

#define EVENT_TYPE_MEMORY_THRESHOLD \
    "MEMORY_THRESHOLD_EXCEEDED"

#define EVENT_TYPE_DISK_THRESHOLD \
    "DISK_THRESHOLD_EXCEEDED"

#define EVENT_TYPE_SYSTEM_LOAD_HIGH \
    "SYSTEM_LOAD_HIGH"

#define EVENT_TYPE_SERVICE_FAILURE \
    "SERVICE_FAILURE"

#define EVENT_TYPE_SERVICE_RECOVERED \
    "SERVICE_RECOVERED"


/*
 * Network Events
 */

#define EVENT_TYPE_NETWORK_INTERFACE_UP \
    "NETWORK_INTERFACE_UP"

#define EVENT_TYPE_NETWORK_INTERFACE_DOWN \
    "NETWORK_INTERFACE_DOWN"

#define EVENT_TYPE_NETWORK_ADDRESS_CHANGED \
    "NETWORK_ADDRESS_CHANGED"

#define EVENT_TYPE_NETWORK_RX_ERRORS \
    "NETWORK_RX_ERRORS"

#define EVENT_TYPE_NETWORK_TX_ERRORS \
    "NETWORK_TX_ERRORS"

#define EVENT_TYPE_NETWORK_CONNECTIVITY_LOST \
    "NETWORK_CONNECTIVITY_LOST"

#define EVENT_TYPE_NETWORK_CONNECTIVITY_RESTORED \
    "NETWORK_CONNECTIVITY_RESTORED"


/*
 * Security Events
 */

#define EVENT_TYPE_AUTH_FAILURE \
    "AUTHENTICATION_FAILURE"

#define EVENT_TYPE_AUTH_SUCCESS \
    "AUTHENTICATION_SUCCESS"

#define EVENT_TYPE_REPEATED_AUTH_FAILURE \
    "REPEATED_AUTHENTICATION_FAILURE"

#define EVENT_TYPE_UNEXPECTED_SERVICE_CHANGE \
    "UNEXPECTED_SERVICE_CHANGE"

#define EVENT_TYPE_UNEXPECTED_NETWORK_CHANGE \
    "UNEXPECTED_NETWORK_CHANGE"

#define EVENT_TYPE_SECURITY_RULE_MATCH \
    "SECURITY_RULE_MATCH"


/*
 * Event Type Catalog Version
 *
 * This identifies the event vocabulary,
 * not the SQLite database schema.
 */
#define EVENT_TYPE_CATALOG_VERSION 1


/*
 * Event Type Validation
 *
 * Returns:
 *  1 = Recognized event type
 *  0 = Unknown event type
 */
int event_type_is_valid(
    const char *event_type);


/*
 * Event Type Description
 *
 * Returns a human-readable description.
 *
 * Returns NULL for an unknown event type.
 *
 * The returned pointer refers to static
 * storage and must not be freed.
 */
const char *event_type_description(
    const char *event_type);


/*
 * Event Type Category Lookup
 *
 * Writes the event category through
 * the caller-provided output pointer.
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid argument or unknown type
 */
int event_type_get_category(
    const char *event_type,
    event_category_t *category);


#endif /* EVENT_TYPES_H */
