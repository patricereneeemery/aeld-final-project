#ifndef EVENT_PROCESSOR_H
#define EVENT_PROCESSOR_H

#include "event-collector.h"

/*
 * AESD Monitor
 *
 * Unified Event Processor
 *
 * Routes validated events to registered
 * processing services.
 *
 * The processor does not own event data
 * and does not allocate event memory.
 */


/*
 * Event Processing Service Callback
 *
 * envelope:
 *   Read-only event information.
 *
 * context:
 *   Service-specific application data.
 *
 * Returns:
 *  0 = Success
 * -1 = Processing failure
 *
 * The callback must not retain borrowed
 * event pointers after returning.
 */
typedef int (*event_processor_service_fn)(
    const event_envelope_t *envelope,
    void *context);


/*
 * Event Processor
 *
 * Maintains registered processing
 * services and their contexts.
 *
 * Services are configured during
 * initialization, before concurrent
 * event submissions begin.
 */
typedef struct
{
    event_processor_service_fn detection;
    void *detection_context;

    event_processor_service_fn persistence;
    void *persistence_context;

} event_processor_t;


/*
 * Initialize Event Processor
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid argument
 */
int event_processor_init(
    event_processor_t *processor);


/*
 * Register Detection Service
 *
 * A non-NULL callback is required.
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid argument
 */
int event_processor_set_detection(
    event_processor_t *processor,
    event_processor_service_fn service,
    void *context);


/*
 * Register Persistence Service
 *
 * A non-NULL callback is required.
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid argument
 */
int event_processor_set_persistence(
    event_processor_t *processor,
    event_processor_service_fn service,
    void *context);


/*
 * Process Event
 *
 * Validates the event envelope.
 *
 * Calls registered services in order:
 *   1. Detection
 *   2. Persistence
 *
 * Returns:
 *  0 = All registered services succeeded
 * -1 = Validation or processing failure
 *
 * At least one service must be registered.
 *
 * This is synchronous processing.
 */
int event_processor_process(
    const event_envelope_t *envelope,
    void *context);

#endif /* EVENT_PROCESSOR_H */
