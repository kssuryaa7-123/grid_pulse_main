#ifndef __NETWORK_MANAGER_H__
#define __NETWORK_MANAGER_H__

#include <string>

// Verify internet connectivity by resolving the broker hostname
bool Network_CheckConnectivity(const std::string &host);

// Reset the Wi-Fi interface using NetworkManager or wpa_supplicant
void Network_ResetInterface(void);

#endif /* __NETWORK_MANAGER_H__ */
