/*
 * AESD Monitor
 *
 * Event Type Catalog Unit Tests
 *
 * Tests event type recognition,
 * descriptions, category lookup,
 * and invalid argument handling.
 */

#include "event-types.h"

#include <stdio.h>
#include <string.h>

static int tests_run = 0;
static int tests_failed = 0;

/*
 * Record Test Result
 */
static void check(
    int condition,
    const char *description)
{
    tests_run++;

    if (condition)
    {
        printf("[PASS] %s\n", description);
    }
    else
    {
        printf("[FAIL] %s\n", description);
        tests_failed++;
    }
}

/*
 * Catalog Test Definition
 */
typedef struct
{
    const char *type;
    event_category_t expected_category;

} event_type_test_t;


/*
 * Test Every Catalog Entry
 */
static void test_catalog(void)
{
    static const event_type_test_t cases[] =
    {
        /* System health */
        { EVENT_TYPE_CPU_THRESHOLD,
          EVENT_SYSTEM_HEALTH },

        { EVENT_TYPE_MEMORY_THRESHOLD,
          EVENT_SYSTEM_HEALTH },

        { EVENT_TYPE_DISK_THRESHOLD,
          EVENT_SYSTEM_HEALTH },

        { EVENT_TYPE_SYSTEM_LOAD_HIGH,
          EVENT_SYSTEM_HEALTH },

        { EVENT_TYPE_SERVICE_FAILURE,
          EVENT_SYSTEM_HEALTH },

        { EVENT_TYPE_SERVICE_RECOVERED,
          EVENT_SYSTEM_HEALTH },

        /* Network */
        { EVENT_TYPE_NETWORK_INTERFACE_UP,
          EVENT_NETWORK },

        { EVENT_TYPE_NETWORK_INTERFACE_DOWN,
          EVENT_NETWORK },

        { EVENT_TYPE_NETWORK_ADDRESS_CHANGED,
          EVENT_NETWORK },

        { EVENT_TYPE_NETWORK_RX_ERRORS,
          EVENT_NETWORK },

        { EVENT_TYPE_NETWORK_TX_ERRORS,
          EVENT_NETWORK },

        { EVENT_TYPE_NETWORK_CONNECTIVITY_LOST,
          EVENT_NETWORK },

        { EVENT_TYPE_NETWORK_CONNECTIVITY_RESTORED,
          EVENT_NETWORK },

        /* Security */
        { EVENT_TYPE_AUTH_FAILURE,
          EVENT_SECURITY },

        { EVENT_TYPE_AUTH_SUCCESS,
          EVENT_SECURITY },

        { EVENT_TYPE_REPEATED_AUTH_FAILURE,
          EVENT_SECURITY },

        { EVENT_TYPE_UNEXPECTED_SERVICE_CHANGE,
          EVENT_SECURITY },

        { EVENT_TYPE_UNEXPECTED_NETWORK_CHANGE,
          EVENT_SECURITY },

        { EVENT_TYPE_SECURITY_RULE_MATCH,
          EVENT_SECURITY }
    };

    size_t i;
    size_t count = sizeof(cases) / sizeof(cases[0]);

    for (i = 0; i < count; i++)
    {
        event_category_t category =
            EVENT_SYSTEM_HEALTH;

        const char *description =
            event_type_description(cases[i].type);

        char label[128];

        snprintf(
            label,
            sizeof(label),
            "Recognize %s",
            cases[i].type);

        check(
            event_type_is_valid(cases[i].type) == 1,
            label);

        snprintf(
            label,
            sizeof(label),
            "Describe %s",
            cases[i].type);

        check(
            description != NULL &&
            description[0] != '\0',
            label);

        snprintf(
            label,
            sizeof(label),
            "Classify %s",
            cases[i].type);

        check(
            event_type_get_category(
                cases[i].type,
                &category) == 0 &&
            category == cases[i].expected_category,
            label);
    }
}


/*
 * Test Invalid Inputs
 */
static void test_invalid_inputs(void)
{
    event_category_t category = EVENT_NETWORK;

    check(
        event_type_is_valid(NULL) == 0,
        "Reject NULL event type");

    check(
        event_type_is_valid("") == 0,
        "Reject empty event type");

    check(
        event_type_is_valid("UNKNOWN_EVENT") == 0,
        "Reject unknown event type");

    check(
        event_type_description(NULL) == NULL,
        "NULL description lookup");

    check(
        event_type_description("UNKNOWN_EVENT") == NULL,
        "Unknown description lookup");

    check(
        event_type_get_category(
            EVENT_TYPE_AUTH_FAILURE,
            NULL) == -1,
        "Reject NULL category output");

    check(
        event_type_get_category(
            NULL,
            &category) == -1,
        "Reject NULL category lookup");

    check(
        event_type_get_category(
            "UNKNOWN_EVENT",
            &category) == -1,
        "Reject unknown category lookup");

    check(
        category == EVENT_NETWORK,
        "Preserve output on lookup failure");

    check(
        event_type_is_valid(
            "authentication_failure") == 0,
        "Event identifiers are case-sensitive");
}


int main(void)
{
    printf(
        "AESD Monitor Event Type Catalog Tests\n\n");

    test_catalog();

    test_invalid_inputs();

    printf(
        "\nTests: %d\nFailures: %d\n",
        tests_run,
        tests_failed);

    return tests_failed == 0 ? 0 : 1;
}
