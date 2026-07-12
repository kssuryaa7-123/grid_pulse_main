#ifndef __NETWORK_MANAGER_H__
#define __NETWORK_MANAGER_H__

#include <stdint.h>

// Returns 1 if connected (DNS resolves / host is reachable), 0 otherwise
int Network_CheckConnectivity(const char *host);

// Triggers WiFi interface reset via shell commands if connection is lost
void Network_ResetInterface(void);

#endif /* __NETWORK_MANAGER_H__ */
