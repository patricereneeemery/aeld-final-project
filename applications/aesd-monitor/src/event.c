/*
 * AESD Monitor
 *
 * Unified Event Management
 *
 * Event Initialization and Validation
 */

#include "event.h"

#include <stddef.h>
#include <string.h>


/*
 * Initialize Event
 *
 * Clears all event fields and establishes
 * default category and severity values.
 *
 * The caller owns the event structure.
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid argument
 */
int event_init(event_t *event)
{
    if (event == NULL)
    {
        return -1;
    }

    memset(event, 0, sizeof(*event));

    event->category = EVENT_SYSTEM_HEALTH;

    event->severity = EVENT_SEVERITY_INFO;

    return 0;
}


/*
 * Validate Event
 *
 * Verifies that an event contains
 * valid classification values,
 * required strings, and a timestamp.
 *
 * Returns:
 *  0 = Valid event
 * -1 = Invalid event
 */
int event_validate(const event_t *event)
{
    if (event == NULL)
    {
        return -1;
    }

    /*
     * Validate category.
     */
    if (event->category < EVENT_SYSTEM_HEALTH ||
        event->category > EVENT_SECURITY)
    {
        return -1;
    }

    /*
     * Validate severity.
     */
    if (event->severity < EVENT_SEVERITY_INFO ||
        event->severity > EVENT_SEVERITY_CRITICAL)
    {
        return -1;
    }

    /*
     * Validate event identifiers.
     */
    if (event->event_id < 0 ||
        event->timestamp_ms <= 0)
    {
        return -1;
    }

    /*
     * Validate required strings.
     */

    if (event->event_type[0] == '\0' ||
        event->source[0] == '\0' ||
        event->message[0] == '\0')
    {
        return -1;
    }

    /*
     * Verify null termination within
     * each fixed-size buffer.
     */

    if (memchr(event->event_type,
               '\0',
               sizeof(event->event_type)) == NULL)
    {
        return -1;
    }

    if (memchr(event->source,
               '\0',
               sizeof(event->source)) == NULL)
    {
        return -1;
    }

    if (memchr(event->message,
               '\0',
               sizeof(event->message)) == NULL)
    {
        return -1;
    }

    return 0;
}
