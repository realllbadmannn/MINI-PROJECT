import subprocess


def scan_wifi(interface="wlan0"):
    networks = []

    # nmcli command to get detailed WiFi info
    command = [
        "nmcli",
        "-f",
        "IN-USE,SSID,BSSID,CHAN,SIGNAL,SECURITY",
        "dev",
        "wifi",
        "list",
        "ifname",
        interface
    ]

    output = subprocess.check_output(command).decode(errors="ignore")

    lines = output.split("\n")[1:]  # Skip header line

    for line in lines:
        if not line.strip():
            continue

        parts = line.split()

        # Handle SSID with spaces
        # IN-USE column is 1 char (* or blank)
        in_use = parts[0]
        bssid = parts[-4]
        channel = parts[-3]
        signal = parts[-2] + "%"
        encryption = parts[-1]

        ssid = " ".join(parts[1:-4])

        networks.append({
            "SSID": ssid if ssid else "Hidden",
            "BSSID": bssid,
            "Signal": signal,
            "Channel": channel,
            "Encryption": encryption if encryption else "OPEN"
        })

    return networks


def detect_evil_twin(networks):
    ssid_map = {}
    suspicious = []

    for net in networks:
        ssid = net["SSID"]
        bssid = net["BSSID"]

        if ssid not in ssid_map:
            ssid_map[ssid] = [bssid]
        else:
            ssid_map[ssid].append(bssid)

    for ssid, bssids in ssid_map.items():
        if len(set(bssids)) > 1:
            suspicious.append(ssid)

    return suspicious


if __name__ == "__main__":
    nets = scan_wifi("wlan0")

    for n in nets:
        print(n)

    suspicious_networks = detect_evil_twin(nets)

    if suspicious_networks:
        print("\n⚠ Possible Evil Twin Detected:")
        for s in suspicious_networks:
            print(" -", s)
    else:
        print("\nNo suspicious networks detected.")