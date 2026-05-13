#include <iostream>
#include <cstdio>
#include <memory>
#include <array>
#include <algorithm>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>

int main() {

    std::array<char, 512> buffer;

    const char* command =
        "nmcli -t -f SSID,BSSID,CHAN,SIGNAL,SECURITY dev wifi list";

    std::shared_ptr<FILE> pipe(popen(command, "r"), pclose);

    if (!pipe) {
        std::cerr << "Scan failed.\n";
        return 1;
    }

    // Header
    std::cout << std::left
              << std::setw(30) << "SSID"
              << std::setw(22) << "BSSID"
              << std::setw(10) << "CHAN"
              << std::setw(10) << "SIGNAL"
              << std::setw(20) << "SECURITY"
              << "\n";

    std::cout << std::string(95, '-') << "\n";

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {

        std::string line = buffer.data();

        // Remove newline
        if (!line.empty() && line.back() == '\n')
            line.pop_back();

        std::vector<std::string> parts;
        std::stringstream ss(line);
        std::string token;

        while (getline(ss, token, ':')) {
            parts.push_back(token);
        }

        // Need enough fields
        if (parts.size() < 10)
            continue;

        std::string ssid = parts[0];

        // Rebuild MAC address
        std::string bssid =
            parts[1] + ":" + parts[2] + ":" +
            parts[3] + ":" + parts[4] + ":" +
            parts[5] + ":" + parts[6];

        // Remove backslashes
        bssid.erase(
            remove(bssid.begin(), bssid.end(), '\\'),
            bssid.end()
        );

        std::string chan = parts[7];
        std::string signal = parts[8];

        std::string security;
        for (size_t i = 9; i < parts.size(); i++) {
            security += parts[i];
            if (i != parts.size() - 1)
                security += ":";
        }

        if (security.empty())
            security = "OPEN";

        // Print formatted row
        std::cout << std::left
                  << std::setw(30) << ssid
                  << std::setw(22) << bssid
                  << std::setw(10) << chan
                  << std::setw(10) << signal
                  << std::setw(20) << security
                  << "\n";
    }

    return 0;
}
