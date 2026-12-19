/*
 * AESD Monitor
 *
 * Event Collector Implementation
 */

#include "event-collector.h"

#include <stddef.h>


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


int event_collector_submit(
    const event_collector_t *collector,
    const event_t *event)
{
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

    return collector->consumer(
        event,
        collector->context);
}


int event_collector_submit_security(
    const event_collector_t *collector,
    const security_event_t *event)
{
    if (event == NULL)
    {
        return -1;
    }

    if (security_event_validate(event) != 0)
    {
        return -1;
    }

    return event_collector_submit(
        collector,
        &event->base);
}
