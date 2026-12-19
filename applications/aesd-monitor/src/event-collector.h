#ifndef EVENT_COLLECTOR_H
#define EVENT_COLLECTOR_H

#include "event.h"
#include "security-event.h"

/*
 * AESD Monitor
 *
 * Unified Event Collection Interface
 *
 * Collectors produce observations.
 * The processing layer determines
 * what happens to those observations.
 */

/*
 * Event Consumer Callback
 *
 * The consumer receives a read-only
 * event and a caller-provided context.
 *
 * The event pointer is borrowed.
 * The consumer must not retain it
 * after the callback returns.
 *
 * Returns:
 *  0 = Event accepted
 * -1 = Processing failure
 */
typedef int (*event_consumer_fn)(
    const event_t *event,
    void *context);


/*
 * Event Collector
 *
 * Holds the consumer callback and
 * its application-defined context.
 *
 * No dynamic memory ownership.
 */
typedef struct
{
    event_consumer_fn consumer;
    void *context;

} event_collector_t;


/*
 * Initialize Event Collector
 *
 * Registers the event consumer.
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid arguments
 */
int event_collector_init(
    event_collector_t *collector,
    event_consumer_fn consumer,
    void *context);


/*
 * Submit Common Event
 *
 * Validates the event and passes
 * it to the registered consumer.
 *
 * Synchronous operation.
 *
 * Returns:
 *  0 = Accepted
 * -1 = Validation or processing failure
 */
int event_collector_submit(
    const event_collector_t *collector,
    const event_t *event);


/*
 * Submit Security Event
 *
 * Validates the security-specific
 * fields before forwarding the
 * embedded common event.
 *
 * Returns:
 *  0 = Accepted
 * -1 = Validation or processing failure
 */
int event_collector_submit_security(
    const event_collector_t *collector,
    const security_event_t *event);

#endif /* EVENT_COLLECTOR_H */
