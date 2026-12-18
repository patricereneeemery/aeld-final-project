#ifndef EVENT_H
#define EVENT_H

#include <stdint.h>

/*
 * AESD Monitor
 *
 * Unified System Health and Security
 * Event Management
 *
 * Event Model - Phase 1
 *
 * This module defines the common data
 * structures shared by system-health,
 * network, and security monitoring.
 *
 * Events describe observable conditions.
 *
 * Alerts are generated separately when
 * detection rules identify conditions
 * requiring attention.
 */


/*
 * Event Categories
 *
 * Identifies the monitoring subsystem
 * responsible for producing an event.
 */
typedef enum
{
    EVENT_SYSTEM_HEALTH = 0,
    EVENT_NETWORK,
    EVENT_SECURITY

} event_category_t;


/*
 * Event Severity
 *
 * Represents the importance of an event.
 *
 * Severity alone does not determine
 * whether an alert should be generated.
 */
typedef enum
{
    EVENT_SEVERITY_INFO = 0,
    EVENT_SEVERITY_LOW,
    EVENT_SEVERITY_MEDIUM,
    EVENT_SEVERITY_HIGH,
    EVENT_SEVERITY_CRITICAL

} event_severity_t;


/*
 * Event Field Sizes
 *
 * Fixed-size buffers simplify ownership
 * and avoid dynamic allocation within
 * the initial event structure.
 */
#define EVENT_TYPE_SIZE       64
#define EVENT_SOURCE_SIZE     64
#define EVENT_MESSAGE_SIZE   256


/*
 * Structured Event
 *
 * event_id:
 *   0 before database persistence.
 *
 * timestamp_ms:
 *   Unix timestamp in UTC milliseconds.
 *
 * category:
 *   Monitoring subsystem classification.
 *
 * severity:
 *   Event importance classification.
 *
 * event_type:
 *   Machine-readable event identifier.
 *
 * source:
 *   Device, interface, or service name.
 *
 * message:
 *   Human-readable event description.
 */
typedef struct
{
    int64_t event_id;

    int64_t timestamp_ms;

    event_category_t category;

    event_severity_t severity;

    char event_type[EVENT_TYPE_SIZE];

    char source[EVENT_SOURCE_SIZE];

    char message[EVENT_MESSAGE_SIZE];

} event_t;
/*
 * Event Lifecycle Functions
 *
 * event_init:
 *   Initializes an event structure.
 *
 * event_validate:
 *   Checks required event fields.
 *
 * Returns:
 *  0 = Success
 * -1 = Failure
 */

int event_init(event_t *event);

int event_validate(const event_t *event);

#endif /* EVENT_H */
