#include "detection.h"

#include <stddef.h>
#include <string.h>

static int valid_category(event_category_t category)
{
    return category >= EVENT_SYSTEM_HEALTH &&
           category <= EVENT_SECURITY;
}

static int valid_severity(event_severity_t severity)
{
    return severity >= EVENT_SEVERITY_INFO &&
           severity <= EVENT_SEVERITY_CRITICAL;
}

int detection_init(detection_engine_t *engine)
{
    if (engine == NULL)
    {
        return -1;
    }

    memset(engine, 0, sizeof(*engine));
    return 0;
}

int detection_add_rule(detection_engine_t *engine,
                       const detection_rule_t *rule)
{
    event_category_t catalog_category;
    size_t i;

    if (engine == NULL || rule == NULL ||
        engine->rule_count >= DETECTION_MAX_RULES ||
        rule->rule_id == 0 || rule->event_type == NULL ||
        (rule->enabled != 0 && rule->enabled != 1) ||
        !valid_category(rule->category) ||
        !valid_severity(rule->minimum_severity) ||
        !valid_severity(rule->alert_severity) ||
        event_type_get_category(rule->event_type, &catalog_category) != 0 ||
        catalog_category != rule->category)
    {
        return -1;
    }

    for (i = 0; i < engine->rule_count; ++i)
    {
        if (engine->rules[i].rule_id == rule->rule_id)
        {
            return -1;
        }
    }

    engine->rules[engine->rule_count] = *rule;
    engine->rule_count++;
    return 0;
}

int detection_evaluate(const detection_engine_t *engine,
                       const event_envelope_t *envelope,
                       detection_result_t *result)
{
    const event_t *event;
    event_category_t catalog_category;
    size_t i;

    if (result == NULL)
    {
        return -1;
    }
    memset(result, 0, sizeof(*result));

    if (engine == NULL || envelope == NULL ||
        engine->rule_count > DETECTION_MAX_RULES)
    {
        return -1;
    }

    if (envelope->kind == EVENT_PAYLOAD_COMMON)
    {
        if (envelope->base == NULL || envelope->security != NULL ||
            event_validate(envelope->base) != 0)
        {
            return -1;
        }
    }
    else if (envelope->kind == EVENT_PAYLOAD_SECURITY)
    {
        if (envelope->security == NULL ||
            envelope->base != &envelope->security->base ||
            security_event_validate(envelope->security) != 0)
        {
            return -1;
        }
    }
    else
    {
        return -1;
    }

    event = envelope->base;
    if (event_type_get_category(event->event_type,
                                &catalog_category) != 0 ||
        catalog_category != event->category)
    {
        return -1;
    }

    for (i = 0; i < engine->rule_count; ++i)
    {
        const detection_rule_t *rule = &engine->rules[i];
        if (!rule->enabled || rule->category != event->category ||
            event->severity < rule->minimum_severity ||
            strcmp(rule->event_type, event->event_type) != 0)
        {
            continue;
        }

        result->matches[result->match_count].rule_id = rule->rule_id;
        result->matches[result->match_count].alert_severity =
            rule->alert_severity;
        result->match_count++;
    }

    return 0;
}

int detection_service(const event_envelope_t *envelope,
                      void *context)
{
    detection_service_context_t *service =
        (detection_service_context_t *)context;

    if (service == NULL || service->engine == NULL ||
        service->result == NULL)
    {
        return -1;
    }

    return detection_evaluate(service->engine, envelope,
                              service->result);
}
