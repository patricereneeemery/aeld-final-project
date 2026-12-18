#include <stdio.h>
#include <arpa/inet.h>
#include "network.h"

int main(void)
{
    network_interface_t interfaces[16];

    size_t count = 0;

    int result = discover_network_interfaces(
        interfaces,
        16,
        &count);

    if (result == -2)
    {
        fprintf(stderr,
                "Insufficient capacity. "
                "Required: %zu\n",
                count);

        return 1;
    }

    if (result != 0)
    {
        fprintf(stderr,
                "Network discovery failed\n");

        return 1;
    }

    printf("Discovered %zu interfaces:\n",
           count);

    for (size_t i = 0; i < count; i++)
    {
        printf(
            "Interface: %s\n",
            interfaces[i].name);
    char ipv4[INET_ADDRSTRLEN];
    char ipv6[INET6_ADDRSTRLEN];

    if (get_interface_ip(
            interfaces[i].name,
            AF_INET,
            ipv4,
            sizeof(ipv4)) == 0)
       {
            printf("IPv4: %s\n", ipv4);
           }
       else
       {
            printf("IPv4: Not available\n");
       }


    if (get_interface_ip(
            interfaces[i].name,
            AF_INET6,
            ipv6,
            sizeof(ipv6)) == 0)
       {
            printf("IPv6: %s\n", ipv6);
       }
       else
       {
            printf("IPv6: Not available\n");
       }

         char status[32];


    if (get_interface_status(
            interfaces[i].name,
            status,
            sizeof(status)) == 0)
    {
            printf("Status: %s\n", status);
    }
    else
    {
            printf("Status: UNKNOWN\n");
    }

    printf("RX Bytes: %llu\n",
            get_rx_bytes(interfaces[i].name));

    printf("TX Bytes: %llu\n",
        get_tx_bytes(interfaces[i].name));

    }

/*
 * Test Primary Network Interface Selection
 */
const char *primary = get_primary_interface();

if (primary == NULL)
{
    fprintf(stderr,
            "Primary interface detection failed\n");

    return 1;
}

printf("\nPrimary network interface: %s\n",
       primary);
    return 0;
}
