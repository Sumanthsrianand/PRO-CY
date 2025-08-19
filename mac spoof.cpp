#include <iostream>
#include <cstring>
#include <cstdlib>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>

bool changeMACAddress(const char* interface, const char* newMAC) {
    struct ifreq ifr;
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    
    if (sock < 0) {
        perror("Socket creation failed");
        return false;
    }

    strncpy(ifr.ifr_name, interface, IFNAMSIZ);
    sscanf(newMAC, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &ifr.ifr_hwaddr.sa_data[0],
           &ifr.ifr_hwaddr.sa_data[1],
           &ifr.ifr_hwaddr.sa_data[2],
           &ifr.ifr_hwaddr.sa_data[3],
           &ifr.ifr_hwaddr.sa_data[4],
           &ifr.ifr_hwaddr.sa_data[5]);
    
    ifr.ifr_hwaddr.sa_family = ARPHRD_ETHER;

    if (ioctl(sock, SIOCSIFHWADDR, &ifr) < 0) {
        perror("Failed to change MAC address");
        close(sock);
        return false;
    }

    close(sock);
    return true;
}

int main() {
    const char* interface = "en0"; // Example interface
    const char* newMAC = "00:11:22:33:44:55"; // Example MAC address

    if (changeMACAddress(interface, newMAC)) {
        std::cout << "MAC address changed successfully!" << std::endl;
    } else {
        std::cout << "Failed to change MAC address." << std::endl;
    }

    return 0;
}
