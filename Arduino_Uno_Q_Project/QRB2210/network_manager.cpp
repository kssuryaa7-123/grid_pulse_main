#include "network_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>
#include <iostream>

bool Network_CheckConnectivity(const std::string &host) {
    struct addrinfo hints;
    struct addrinfo *result;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(host.c_str(), NULL, &hints, &result);
    if (status == 0) {
        freeaddrinfo(result);
        return true; // Success: Host resolved
    }
    return false;
}

void Network_ResetInterface(void) {
    std::cout << "[NETWORK] WARNING: Lost Wi-Fi connectivity. Restarting interface..." << std::endl;
    
    // Try reconnect via wpa_cli first
    int status = system("wpa_cli reconnect");
    if (status == -1) {
        // Fallback to nmcli
        status = system("nmcli device connect wlan0");
    }
    
    if (status == -1) {
        std::cerr << "[NETWORK] ERROR: Failed to execute Wi-Fi reconnect commands." << std::endl;
    } else {
        std::cout << "[NETWORK] Reconnect command executed." << std::endl;
    }
}
