#!/bin/bash

echo ""
echo "========================================="
echo "AESD PI WIFI TROUBLESHOOTING"
echo "========================================="
echo ""

echo "1. INTERFACES"
ip addr

echo ""
read -p "Press Enter to continue..."

echo "2. WLAN STATUS"
ip addr show wlan0

echo ""
read -p "Press Enter to continue..."

echo "3. WPA SUPPLICANT STATUS"
systemctl status wpa_supplicant --no-pager

echo ""
read -p "Press Enter to continue..."

echo "4. WPA CONFIGURATION"
cat /etc/wpa_supplicant.conf

echo ""
read -p "Press Enter to continue..."

echo "5. SCAN FOR WIFI NETWORKS"
iw dev wlan0 scan | grep SSID

echo ""
echo "IMPORTANT:"
echo "If your SSID is missing, stop and check the hotspot/router."

echo ""
read -p "Press Enter to continue..."

echo "6. CURRENT WIFI LINK"
iw dev wlan0 link

echo ""
read -p "Press Enter to continue..."

echo "7. RESTART WPA SUPPLICANT"

killall wpa_supplicant 2>/dev/null

wpa_supplicant -B \
    -i wlan0 \
    -c /etc/wpa_supplicant.conf

sleep 10

echo ""
echo "Link Status:"
iw dev wlan0 link

echo ""
read -p "Press Enter to continue..."

echo "8. DHCP REQUEST"
udhcpc -i wlan0

echo ""
read -p "Press Enter to continue..."

echo "9. VERIFY IP ADDRESS"
ip addr show wlan0

echo ""
read -p "Press Enter to continue..."

echo "10. VERIFY CONNECTIVITY"
ping -c 4 8.8.8.8

echo ""
read -p "Press Enter to continue..."

echo "11. VERIFY DNS"
ping -c 4 google.com

echo ""
echo "DONE"
echo "========================================="
