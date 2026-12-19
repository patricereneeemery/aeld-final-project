#ifndef DETECTION_H
#define DETECTION_H

#include "event-collector.h"
#include "event-types.h"
#include <stddef.h>

/* Initial bounded, synchronous rule engine. */
#define DETECTION_MAX_RULES 32

typedef struct
{
    unsigned int rule_id;
    const char *event_type; /* Catalog constant; not owned by engine. */
    event_category_t category;
    event_severity_t minimum_severity;
    event_severity_t alert_severity;
    int enabled;
} detection_rule_t;

typedef struct
{
    unsigned int rule_id;
    event_severity_t alert_severity;
} detection_match_t;

typedef struct
{
    size_t match_count;
    detection_match_t matches[DETECTION_MAX_RULES];
} detection_result_t;

typedef struct
{
    detection_rule_t rules[DETECTION_MAX_RULES];
    size_t rule_count;
} detection_engine_t;

/* No heap allocation. Register rules before concurrent submissions. */
int detection_init(detection_engine_t *engine);

/* Copies the rule; IDs must be unique. Returns -1 on invalid/full. */
int detection_add_rule(detection_engine_t *engine,
                       const detection_rule_t *rule);

/* Evaluates one validated envelope. Output is cleared on entry. */
int detection_evaluate(const detection_engine_t *engine,
                       const event_envelope_t *envelope,
                       detection_result_t *result);

/* Callback context must remain alive throughout synchronous processing. */
typedef struct
{
    const detection_engine_t *engine;
    detection_result_t *result;
} detection_service_context_t;

/* Compatible with event_processor_service_fn. */
int detection_service(const event_envelope_t *envelope,
                      void *context);

#endif /* DETECTION_H */
