#include "network.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <stdio.h>
#include <string.h>

int get_interface_ip(
    const char *interface,
    int family,
    char *address,
    size_t size)
{
    struct ifaddrs *ifaddr = NULL;
    struct ifaddrs *ifa;

    const void *address_ptr;

    if (address == NULL || size == 0)
    {
        return -1;
    }

    address[0] = '\0';

    if (interface == NULL ||
        interface[0] == '\0')
    {
        return -1;
    }

    if (family != AF_INET &&
        family != AF_INET6)
    {
        return -1;
    }

    if (getifaddrs(&ifaddr) == -1)
    {
        perror("get_interface_ip: getifaddrs");
        return -1;
    }

    for (ifa = ifaddr;
         ifa != NULL;
         ifa = ifa->ifa_next)
    {
        if (ifa->ifa_name == NULL ||
            ifa->ifa_addr == NULL)
        {
            continue;
        }

        if (strcmp(ifa->ifa_name, interface) != 0 ||
            ifa->ifa_addr->sa_family != family)
        {
            continue;
        }

        if (family == AF_INET)
        {
            const struct sockaddr_in *ipv4 =
                (const struct sockaddr_in *)
                    ifa->ifa_addr;

            address_ptr = &ipv4->sin_addr;
        }
        else
        {
            const struct sockaddr_in6 *ipv6 =
                (const struct sockaddr_in6 *)
                    ifa->ifa_addr;

            address_ptr = &ipv6->sin6_addr;
        }

        if (inet_ntop(
                family,
                address_ptr,
                address,
                (socklen_t)size) == NULL)
        {
            address[0] = '\0';

            freeifaddrs(ifaddr);
            return -1;
        }

        freeifaddrs(ifaddr);
        return 0;
    }

    freeifaddrs(ifaddr);

    return -1;
}


const char *get_primary_interface(void)
{
    struct ifaddrs *ifaddr;
    struct ifaddrs *ifa;

    int eth0_up = 0;
    int wlan0_up = 0;

    if (getifaddrs(&ifaddr) == -1)
    {
        return "lo";
    }

    for (ifa = ifaddr;
         ifa != NULL;
         ifa = ifa->ifa_next)
    {
        if (ifa->ifa_name == NULL)
        {
            continue;
        }

        if ((strcmp(ifa->ifa_name, "eth0") == 0) &&
            (ifa->ifa_flags & IFF_UP))
        {
            eth0_up = 1;
        }

        if ((strcmp(ifa->ifa_name, "wlan0") == 0) &&
            (ifa->ifa_flags & IFF_UP))
        {
            wlan0_up = 1;
        }
    }

    freeifaddrs(ifaddr);

    if (eth0_up)
    {
        return "eth0";
    }

    if (wlan0_up)
    {
        return "wlan0";
    }

    return "lo";
}

int get_ip_address(
    const char *interface,
    char *ip_address,
    size_t size)
{
    struct ifaddrs *ifaddr = NULL;
    struct ifaddrs *ifa;

    if (ip_address == NULL || size == 0)
    {
        return -1;
    }

    ip_address[0] = '\0';

    if (interface == NULL ||
        interface[0] == '\0')
    {
        return -1;
    }

    if (getifaddrs(&ifaddr) == -1)
    {
        return -1;
    }

    for (ifa = ifaddr;
         ifa != NULL;
         ifa = ifa->ifa_next)
    {
        if (ifa->ifa_name == NULL ||
            ifa->ifa_addr == NULL)
        {
            continue;
        }

        if (ifa->ifa_addr->sa_family != AF_INET ||
            strcmp(ifa->ifa_name, interface) != 0)
        {
            continue;
        }

        const struct sockaddr_in *addr =
            (const struct sockaddr_in *)
                ifa->ifa_addr;

        if (inet_ntop(
                AF_INET,
                &addr->sin_addr,
                ip_address,
                (socklen_t)size) != NULL)
        {
            freeifaddrs(ifaddr);
            return 0;
        }

        break;
    }

    freeifaddrs(ifaddr);

    ip_address[0] = '\0';

    /*
     * Preserve existing N/A behavior
     * only when the buffer is large enough.
     */
    if (size >= sizeof("N/A"))
    {
        memcpy(
            ip_address,
            "N/A",
            sizeof("N/A"));
    }

    return -1;
}


int get_interface_status(
    const char *interface,
    char *status,
    size_t size)
{
    struct ifaddrs *ifaddr = NULL;
    struct ifaddrs *ifa;

    const char *state = "UNKNOWN";

    int found = 0;
    int written;

    if (status == NULL || size == 0)
    {
        return -1;
    }

    status[0] = '\0';

    if (interface == NULL ||
        interface[0] == '\0')
    {
        return -1;
    }

    if (getifaddrs(&ifaddr) == -1)
    {
        return -1;
    }

    for (ifa = ifaddr;
         ifa != NULL;
         ifa = ifa->ifa_next)
    {
        if (ifa->ifa_name == NULL)
        {
            continue;
        }

        if (strcmp(ifa->ifa_name, interface) == 0)
        {
            state =
                (ifa->ifa_flags & IFF_UP)
                ? "UP"
                : "DOWN";

            found = 1;
            break;
        }
    }

    freeifaddrs(ifaddr);

    written = snprintf(
        status,
        size,
        "%s",
        state);

    if (written < 0 ||
        (size_t)written >= size)
    {
        status[0] = '\0';
        return -1;
    }

    return found ? 0 : -1;
}


    

unsigned long long get_rx_bytes(
    const char *interface)
{
    FILE *fp;
    char line[512];

    if (interface == NULL ||
        interface[0] == '\0')
    {
        return 0;
    }

    fp = fopen("/proc/net/dev", "r");

    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(
               line,
               sizeof(line),
               fp) != NULL)
    {
        char if_name[32];

        unsigned long long rx_bytes;

        if (sscanf(
                line,
                " %31[^:]: %llu",
                if_name,
                &rx_bytes) == 2)
        {
            if (strcmp(if_name, interface) == 0)
            {
                fclose(fp);
                return rx_bytes;
            }
        }
    }

    fclose(fp);

    return 0;
}


unsigned long long get_tx_bytes(
    const char *interface)
{
    FILE *fp;
    char line[512];

    if (interface == NULL ||
        interface[0] == '\0')
    {
        return 0;
    }

    fp = fopen("/proc/net/dev", "r");

    if (fp == NULL)
    {
        return 0;
    }

    while (fgets(
               line,
               sizeof(line),
               fp) != NULL)
    {
        char if_name[32];

        unsigned long long counters[16];

        int matched = sscanf(
            line,
            " %31[^:]:"
            " %llu %llu %llu %llu"
            " %llu %llu %llu %llu"
            " %llu %llu %llu %llu"
            " %llu %llu %llu %llu",
            if_name,
            &counters[0],
            &counters[1],
            &counters[2],
            &counters[3],
            &counters[4],
            &counters[5],
            &counters[6],
            &counters[7],
            &counters[8],
            &counters[9],
            &counters[10],
            &counters[11],
            &counters[12],
            &counters[13],
            &counters[14],
            &counters[15]);

        if (matched == 17 &&
            strcmp(if_name, interface) == 0)
        {
            fclose(fp);

            /*
             * Index 8 contains TX bytes.
             */
            return counters[8];
        }
    }

    fclose(fp);

    return 0;
}

/*
 * Discover Network Interfaces
 *
 * Enumerates available Linux network
 * interfaces using getifaddrs().
 *
 * Each unique interface is returned
 * once, regardless of how many
 * IP addresses it has.
 *
 * Results are copied into the
 * caller-provided array.
 */
int discover_network_interfaces(
    network_interface_t *interfaces,
    size_t capacity,
    size_t *count)
{
    struct ifaddrs *ifaddr = NULL;
    struct ifaddrs *current;
    struct ifaddrs *previous;

    size_t discovered = 0;
    size_t index = 0;

    int duplicate;

    /*
     * Validate input arguments.
     */
    if (count == NULL)
    {
        return -1;
    }

    *count = 0;

    if (interfaces == NULL && capacity != 0)
    {
        return -1;
    }

    /*
     * Retrieve Linux network interfaces.
     */
    if (getifaddrs(&ifaddr) == -1)
    {
        perror(
            "discover_network_interfaces: getifaddrs");

        return -1;
    }

    /*
     * First pass:
     * Count unique interface names.
     */
    for (current = ifaddr;
         current != NULL;
         current = current->ifa_next)
    {
        if (current->ifa_name == NULL)
        {
            continue;
        }

        duplicate = 0;

        for (previous = ifaddr;
             previous != current;
             previous = previous->ifa_next)
        {
            if (previous->ifa_name != NULL &&
                strcmp(
                    previous->ifa_name,
                    current->ifa_name) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (!duplicate)
        {
            discovered++;
        }
    }

    /*
     * Store the required array capacity.
     */
    *count = discovered;

    if (discovered > capacity)
    {
        freeifaddrs(ifaddr);
        return -2;
    }

    /*
     * Second pass:
     * Copy unique interface information.
     */
    for (current = ifaddr;
         current != NULL;
         current = current->ifa_next)
    {
        if (current->ifa_name == NULL)
        {
            continue;
        }

        duplicate = 0;

        for (previous = ifaddr;
             previous != current;
             previous = previous->ifa_next)
        {
            if (previous->ifa_name != NULL &&
                strcmp(
                    previous->ifa_name,
                    current->ifa_name) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            continue;
        }

        /*
         * Prevent truncated interface names.
         */
        if (strlen(current->ifa_name) >=
            sizeof(interfaces[index].name))
        {
            freeifaddrs(ifaddr);
            *count = 0;
            return -1;
        }

        /*
         * Copy the interface name.
         */
        strcpy(
            interfaces[index].name,
            current->ifa_name);

        /*
         * Copy interface flags.
         */
        interfaces[index].flags =
            current->ifa_flags;

        index++;
    }

    /*
     * Release allocated resources.
     */
    freeifaddrs(ifaddr);

    return 0;
}

/*
 * Get Interface IP Address
 *
 * Retrieves the first IPv4 or IPv6
 * address assigned to the specified
 * Linux network interface.
 *
 * Returns:
 *  0 = Success
 * -1 = Failure
 */
int get_interface_ip(
    const char *interface,
    int family,
    char *address,
    size_t size)
{
    struct ifaddrs *ifaddr = NULL;
    struct ifaddrs *ifa;

    const void *address_ptr;

    if (interface == NULL ||
        address == NULL ||
        size == 0)
    {
        return -1;
    }

    address[0] = '\0';

    if (family != AF_INET &&
        family != AF_INET6)
    {
        return -1;
    }

    if (getifaddrs(&ifaddr) == -1)
    {
        perror("get_interface_ip: getifaddrs");
        return -1;
    }

    for (ifa = ifaddr;
         ifa != NULL;
         ifa = ifa->ifa_next)
    {
        if (ifa->ifa_name == NULL ||
            ifa->ifa_addr == NULL)
        {
            continue;
        }

        if (strcmp(ifa->ifa_name,
                   interface) != 0)
        {
            continue;
        }

        if (ifa->ifa_addr->sa_family != family)
        {
            continue;
        }

        if (family == AF_INET)
        {
            const struct sockaddr_in *ipv4 =
                (const struct sockaddr_in *)
                    ifa->ifa_addr;

            address_ptr = &ipv4->sin_addr;
        }
        else
        {
            const struct sockaddr_in6 *ipv6 =
                (const struct sockaddr_in6 *)
                    ifa->ifa_addr;

            address_ptr = &ipv6->sin6_addr;
        }

        if (inet_ntop(
                family,
                address_ptr,
                address,
                (socklen_t)size) == NULL)
        {
            freeifaddrs(ifaddr);
            return -1;
        }

        freeifaddrs(ifaddr);

        return 0;
    }

    freeifaddrs(ifaddr);

    return -1;
}


