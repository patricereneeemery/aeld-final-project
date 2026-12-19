/*
 * AESD Monitor
 *
 * Unified Event Processor Implementation
 *
 * Routes validated events to registered
 * detection and persistence services.
 */

#include "event-processor.h"

#include <stddef.h>
#include <string.h>


/*
 * Initialize Event Processor
 */
int event_processor_init(
    event_processor_t *processor)
{
    if (processor == NULL)
    {
        return -1;
    }

    memset(
        processor,
        0,
        sizeof(*processor));

    return 0;
}


/*
 * Register Detection Service
 */
int event_processor_set_detection(
    event_processor_t *processor,
    event_processor_service_fn service,
    void *context)
{
    if (processor == NULL ||
        service == NULL)
    {
        return -1;
    }

    processor->detection = service;
    processor->detection_context = context;

    return 0;
}


/*
 * Register Persistence Service
 */
int event_processor_set_persistence(
    event_processor_t *processor,
    event_processor_service_fn service,
    void *context)
{
    if (processor == NULL ||
        service == NULL)
    {
        return -1;
    }

    processor->persistence = service;
    processor->persistence_context = context;

    return 0;
}


/*
 * Validate Event Envelope
 */
static int validate_envelope(
    const event_envelope_t *envelope)
{
    if (envelope == NULL)
    {
        return -1;
    }

    switch (envelope->kind)
    {
        case EVENT_PAYLOAD_COMMON:

            if (envelope->base == NULL ||
                envelope->security != NULL)
            {
                return -1;
            }

            return event_validate(
                envelope->base);

        case EVENT_PAYLOAD_SECURITY:

            if (envelope->security == NULL ||
                envelope->base !=
                    &envelope->security->base)
            {
                return -1;
            }

            return security_event_validate(
                envelope->security);

        default:
            return -1;
    }
}


/*
 * Process Event
 *
 * Detection runs before persistence.
 *
 * If detection fails, processing stops
 * and persistence is not attempted.
 *
 * This is an initial processing policy.
 * We will revisit it when implementing
 * reliable event persistence.
 */
int event_processor_process(
    const event_envelope_t *envelope,
    void *context)
{
    event_processor_t *processor =
        (event_processor_t *)context;

    if (processor == NULL)
    {
        return -1;
    }

    if (validate_envelope(envelope) != 0)
    {
        return -1;
    }

    /*
     * Reject an unconfigured processor.
     */
    if (processor->detection == NULL &&
        processor->persistence == NULL)
    {
        return -1;
    }

    /*
     * Execute Detection Service
     */
    if (processor->detection != NULL)
    {
        if (processor->detection(
                envelope,
                processor->detection_context) != 0)
        {
            return -1;
        }
    }

    /*
     * Execute Persistence Service
     */
    if (processor->persistence != NULL)
    {
        if (processor->persistence(
                envelope,
                processor->persistence_context) != 0)
        {
            return -1;
        }
    }

    return 0;
}
