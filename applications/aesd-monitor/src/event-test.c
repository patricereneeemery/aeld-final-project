/*
 * AESD Monitor
 *
 * Event Model Unit Tests
 *
 * Tests event initialization,
 * validation, and buffer safety.
 */

#include "event.h"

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
 * Prepare a Complete Valid Event
 *
 * Uses fixed test values.
 * No system clock or database required.
 */
static void prepare_valid_event(event_t *event)
{
    if (event_init(event) != 0)
    {
        return;
    }

    event->timestamp_ms = 1000;

    event->category = EVENT_NETWORK;

    event->severity = EVENT_SEVERITY_INFO;

    strcpy(
        event->event_type,
        "NETWORK_INTERFACE_UP");

    strcpy(
        event->source,
        "enp0s3");

    strcpy(
        event->message,
        "Network interface is available");
}

/*
 * Execute Event Tests
 */
int main(void)
{
    event_t event;

    printf("AESD Monitor Event Tests\n\n");

    /*
     * Initialization Tests
     */
    check(
        event_init(&event) == 0,
        "Initialize valid event");

    check(
        event_init(NULL) == -1,
        "Reject NULL initialization");

    check(
        event.category == EVENT_SYSTEM_HEALTH,
        "Default category");

    check(
        event.severity == EVENT_SEVERITY_INFO,
        "Default severity");

    check(
        event.event_id == 0 &&
        event.timestamp_ms == 0,
        "Initialize identifiers");

    /*
     * Validation Tests
     */
    check(
        event_validate(NULL) == -1,
        "Reject NULL validation");

    check(
        event_validate(&event) == -1,
        "Reject incomplete event");

    prepare_valid_event(&event);

    check(
        event_validate(&event) == 0,
        "Accept complete event");

    /*
     * Invalid Category
     */
    event.category = (event_category_t)-1;

    check(
        event_validate(&event) == -1,
        "Reject invalid category");

    prepare_valid_event(&event);

    /*
     * Invalid Severity
     */
    event.severity =
        (event_severity_t)(EVENT_SEVERITY_CRITICAL + 1);

    check(
        event_validate(&event) == -1,
        "Reject invalid severity");

    prepare_valid_event(&event);

    /*
     * Missing Timestamp
     */
    event.timestamp_ms = 0;

    check(
        event_validate(&event) == -1,
        "Reject missing timestamp");

    prepare_valid_event(&event);

    /*
     * Invalid Event ID
     */
    event.event_id = -1;

    check(
        event_validate(&event) == -1,
        "Reject negative event ID");

    prepare_valid_event(&event);

    /*
     * Missing Required Fields
     */
    event.event_type[0] = '\0';

    check(
        event_validate(&event) == -1,
        "Reject empty event type");

    prepare_valid_event(&event);

    event.source[0] = '\0';

    check(
        event_validate(&event) == -1,
        "Reject empty source");

    prepare_valid_event(&event);

    event.message[0] = '\0';

    check(
        event_validate(&event) == -1,
        "Reject empty message");

    /*
     * Buffer Termination Tests
     */
    prepare_valid_event(&event);

    memset(
        event.event_type,
        'A',
        sizeof(event.event_type));

    check(
        event_validate(&event) == -1,
        "Reject unterminated event type");

    prepare_valid_event(&event);

    memset(
        event.source,
        'B',
        sizeof(event.source));

    check(
        event_validate(&event) == -1,
        "Reject unterminated source");

    prepare_valid_event(&event);

    memset(
        event.message,
        'C',
        sizeof(event.message));

    check(
        event_validate(&event) == -1,
        "Reject unterminated message");

    /*
     * Test Summary
     */
    printf(
        "\nTests: %d\nFailures: %d\n",
        tests_run,
        tests_failed);

    return tests_failed == 0 ? 0 : 1;
}
