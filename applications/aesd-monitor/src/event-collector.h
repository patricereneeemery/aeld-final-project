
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
 * Event Payload Kind
 *
 * Identifies the event representation
 * carried by the envelope.
 */
typedef enum
{
    EVENT_PAYLOAD_COMMON = 0,
    EVENT_PAYLOAD_SECURITY

} event_payload_kind_t;


/*
 * Event Envelope
 *
 * base always references the common
 * event information.
 *
 * security is non-NULL only for
 * security event payloads.
 *
 * All pointers are borrowed and remain
 * valid only during synchronous dispatch.
 *
 * Consumers must not retain these
 * pointers after the callback returns.
 */
typedef struct
{
    event_payload_kind_t kind;

    const event_t *base;

    const security_event_t *security;

} event_envelope_t;


/*
 * Event Consumer Callback
 *
 * Receives a read-only event envelope
 * and a caller-provided context.
 *
 * Returns:
 *  0 = Event accepted
 * -1 = Processing failure
 */
typedef int (*event_consumer_fn)(
    const event_envelope_t *envelope,
    void *context);


/*
 * Event Collector
 *
 * Holds the consumer callback and
 * its application-defined context.
 *
 * The caller owns this structure
 * and the callback context.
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
 * Validates the common event and
 * forwards it in a typed envelope.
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
 * Validates and forwards the complete
 * security event, including IP addresses,
 * ports, and username context.
 *
 * Synchronous operation.
 *
 * Returns:
 *  0 = Accepted
 * -1 = Validation or processing failure
 */
int event_collector_submit_security(
    const event_collector_t *collector,
    const security_event_t *event);

#endif /* EVENT_COLLECTOR_H */
