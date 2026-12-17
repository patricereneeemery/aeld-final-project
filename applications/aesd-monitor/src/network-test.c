#include <stdio.h>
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
    }

    return 0;
}
