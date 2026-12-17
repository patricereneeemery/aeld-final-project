#ifndef NETWORK_H
#define NETWORK_H

#include <stddef.h>
#include <net/if.h>
#include <sys/socket.h>

/*
 * Network Interface Information
 *
 * Stores the name and flags of
 * a discovered Linux network interface.
 */
typedef struct
{
    char name[IF_NAMESIZE];
    unsigned int flags;

} network_interface_t;

/*
 * Existing Networking Functions
 */

const char *get_primary_interface(void);

int get_ip_address(
    const char *interface,
    char *ip_address,
    size_t size);

int get_interface_status(
    const char *interface,
    char *status,
    size_t size);

unsigned long long get_rx_bytes(
    const char *interface);

unsigned long long get_tx_bytes(
    const char *interface);

/*
 * Discover Network Interfaces
 *
 * Returns discovered interface names
 * and flags through an output array.
 *
 * Return values:
 *  0 = Success
 * -1 = Error
 * -2 = Insufficient array capacity
 *
 * count receives the number of unique
 * interfaces required, or stored on success.
 */
int discover_network_interfaces(
    network_interface_t *interfaces,
    size_t capacity,
    size_t *count);
    
/*
 * Retrieve IPv4 or IPv6 Address
 *
 * family:
 * AF_INET  = IPv4
 * AF_INET6 = IPv6
 *
 * Returns:
 *  0 = Success
 * -1 = Failure
 */
int get_interface_ip(
    const char *interface,
    int family,
    char *address,
    size_t size);


#endif /* NETWORK_H */
