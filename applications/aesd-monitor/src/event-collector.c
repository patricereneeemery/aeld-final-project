
/*
 * AESD Monitor
 *
 * Typed Event Collector Implementation
 *
 * Preserves complete security-event
 * context during synchronous dispatch.
 */

#include "event-collector.h"

#include <stddef.h>


/*
 * Initialize Event Collector
 */
int event_collector_init(
    event_collector_t *collector,
    event_consumer_fn consumer,
    void *context)
{
    if (collector == NULL || consumer == NULL)
    {
        return -1;
    }

    collector->consumer = consumer;
    collector->context = context;

    return 0;
}


/*
 * Submit Common Event
 */
int event_collector_submit(
    const event_collector_t *collector,
    const event_t *event)
{
    event_envelope_t envelope;

    if (collector == NULL ||
        collector->consumer == NULL ||
        event == NULL)
    {
        return -1;
    }

    if (event_validate(event) != 0)
    {
        return -1;
    }

    /*
     * Construct common event envelope.
     */
    envelope.kind = EVENT_PAYLOAD_COMMON;
    envelope.base = event;
    envelope.security = NULL;

    /*
     * Dispatch synchronously.
     */
    return collector->consumer(
        &envelope,
        collector->context);
}


/*
 * Submit Security Event
 *
 * Preserves the complete security
 * event during synchronous dispatch.
 */
int event_collector_submit_security(
    const event_collector_t *collector,
    const security_event_t *event)
{
    event_envelope_t envelope;

    if (collector == NULL ||
        collector->consumer == NULL ||
        event == NULL)
    {
        return -1;
    }

    if (security_event_validate(event) != 0)
    {
        return -1;
    }

    /*
     * Construct security event envelope.
     *
     * Both pointers refer to the same
     * underlying security event.
     */
    envelope.kind = EVENT_PAYLOAD_SECURITY;
    envelope.base = &event->base;
    envelope.security = event;

    /*
     * Dispatch the complete event
     * synchronously.
     */
    return collector->consumer(
        &envelope,
        collector->context);
}
