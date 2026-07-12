#include "network_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

/* Check connectivity by trying to resolve the hostname */
int Network_CheckConnectivity(const char *host)
{
  struct addrinfo hints;
  struct addrinfo *result;
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;     // IPv4 or IPv6
  hints.ai_socktype = SOCK_STREAM; // TCP

  int status = getaddrinfo(host, NULL, &hints, &result);
  if (status == 0)
  {
    freeaddrinfo(result);
    return 1; // Success: Host resolved, network is up
  }

  return 0; // Failed: DNS resolution failed, network is down
}

/* Reset the Wi-Fi interface using standard Linux network commands */
void Network_ResetInterface(void)
{
  printf("[NETWORK] WARNING: Lost Wi-Fi connectivity. Restarting interface...\n");
  
  // 1. Try to reconnect using wpa_cli (standard on most Qualcomm embedded boards)
  int status = system("wpa_cli reconnect");
  if (status == -1)
  {
    // 2. Fallback to nmcli if NetworkManager is running
    status = system("nmcli device connect wlan0");
  }
  
  if (status == -1)
  {
    printf("[NETWORK] ERROR: Failed to execute Wi-Fi interface reset command.\n");
  }
  else
  {
    printf("[NETWORK] Reconnect command dispatched successfully.\n");
  }
}
