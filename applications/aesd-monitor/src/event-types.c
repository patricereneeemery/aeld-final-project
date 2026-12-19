/*
 * AESD Monitor
 *
 * Unified Health and Security
 * Event Type Catalog
 *
 * Provides event type validation,
 * descriptions, and category lookup.
 */

#include "event-types.h"

#include <stddef.h>
#include <string.h>


/*
 * Event Type Definition
 *
 * Associates a machine-readable event
 * identifier with its description
 * and monitoring category.
 */
typedef struct
{
    const char *type;
    const char *description;
    event_category_t category;

} event_type_definition_t;


/*
 * Event Type Catalog
 *
 * This table is the authoritative
 * collection of supported event types.
 *
 * Catalog entries are immutable.
 */
static const event_type_definition_t event_catalog[] =
{
    /*
     * System Health Events
     */
    {
        EVENT_TYPE_CPU_THRESHOLD,
        "CPU threshold exceeded",
        EVENT_SYSTEM_HEALTH
    },
    {
        EVENT_TYPE_MEMORY_THRESHOLD,
        "Memory threshold exceeded",
        EVENT_SYSTEM_HEALTH
    },
    {
        EVENT_TYPE_DISK_THRESHOLD,
        "Disk threshold exceeded",
        EVENT_SYSTEM_HEALTH
    },
    {
        EVENT_TYPE_SYSTEM_LOAD_HIGH,
        "System load is high",
        EVENT_SYSTEM_HEALTH
    },
    {
        EVENT_TYPE_SERVICE_FAILURE,
        "Service failed",
        EVENT_SYSTEM_HEALTH
    },
    {
        EVENT_TYPE_SERVICE_RECOVERED,
        "Service recovered",
        EVENT_SYSTEM_HEALTH
    },

    /*
     * Network Events
     */
    {
        EVENT_TYPE_NETWORK_INTERFACE_UP,
        "Network interface is up",
        EVENT_NETWORK
    },
    {
        EVENT_TYPE_NETWORK_INTERFACE_DOWN,
        "Network interface is down",
        EVENT_NETWORK
    },
    {
        EVENT_TYPE_NETWORK_ADDRESS_CHANGED,
        "Network address changed",
        EVENT_NETWORK
    },
    {
        EVENT_TYPE_NETWORK_RX_ERRORS,
        "Network receive errors observed",
        EVENT_NETWORK
    },
    {
        EVENT_TYPE_NETWORK_TX_ERRORS,
        "Network transmit errors observed",
        EVENT_NETWORK
    },
    {
        EVENT_TYPE_NETWORK_CONNECTIVITY_LOST,
        "Network connectivity lost",
        EVENT_NETWORK
    },
    {
        EVENT_TYPE_NETWORK_CONNECTIVITY_RESTORED,
        "Network connectivity restored",
        EVENT_NETWORK
    },

    /*
     * Security Events
     */
    {
        EVENT_TYPE_AUTH_FAILURE,
        "Authentication attempt failed",
        EVENT_SECURITY
    },
    {
        EVENT_TYPE_AUTH_SUCCESS,
        "Authentication succeeded",
        EVENT_SECURITY
    },
    {
        EVENT_TYPE_REPEATED_AUTH_FAILURE,
        "Repeated authentication failures detected",
        EVENT_SECURITY
    },
    {
        EVENT_TYPE_UNEXPECTED_SERVICE_CHANGE,
        "Unexpected service change",
        EVENT_SECURITY
    },
    {
        EVENT_TYPE_UNEXPECTED_NETWORK_CHANGE,
        "Unexpected network change",
        EVENT_SECURITY
    },
    {
        EVENT_TYPE_SECURITY_RULE_MATCH,
        "Security detection rule matched",
        EVENT_SECURITY
    }
};


/*
 * Find Event Type
 *
 * Searches the internal catalog for
 * a matching event identifier.
 *
 * Returns:
 * Pointer to matching catalog entry.
 * NULL if no match exists.
 *
 * The returned pointer must not be freed.
 */
static const event_type_definition_t *find_event_type(
    const char *event_type)
{
    size_t i;

    if (event_type == NULL)
    {
        return NULL;
    }

    for (i = 0;
         i < sizeof(event_catalog) /
             sizeof(event_catalog[0]);
         i++)
    {
        if (strcmp(
                event_type,
                event_catalog[i].type) == 0)
        {
            return &event_catalog[i];
        }
    }

    return NULL;
}


/*
 * Validate Event Type
 *
 * Returns:
 *  1 = Recognized event type
 *  0 = Unknown event type
 */
int event_type_is_valid(
    const char *event_type)
{
    return find_event_type(event_type) != NULL;
}


/*
 * Retrieve Event Type Description
 *
 * Returns:
 * Description string on success.
 * NULL for unknown event types.
 */
const char *event_type_description(
    const char *event_type)
{
    const event_type_definition_t *entry;

    entry = find_event_type(event_type);

    if (entry == NULL)
    {
        return NULL;
    }

    return entry->description;
}


/*
 * Retrieve Event Category
 *
 * Returns:
 *  0 = Success
 * -1 = Invalid argument or unknown type
 */
int event_type_get_category(
    const char *event_type,
    event_category_t *category)
{
    const event_type_definition_t *entry;

    if (category == NULL)
    {
        return -1;
    }

    entry = find_event_type(event_type);

    if (entry == NULL)
    {
        return -1;
    }

    *category = entry->category;

    return 0;
}
