#!/bin/sh

echo ""
echo "========================================="
echo "AESD PI WIFI TROUBLESHOOTING"
echo "========================================="
echo ""

echo "1. INTERFACES"
echo "-----------------------------------------"
ip addr

echo ""
read -p "Press Enter to continue..."

echo ""
echo "2. WLAN STATUS"
echo "-----------------------------------------"
ip addr show wlan0

echo ""
read -p "Press Enter to continue..."

echo ""
echo "3. WPA SUPPLICANT STATUS"
echo "-----------------------------------------"
systemctl status wpa_supplicant --no-pager

echo ""
read -p "Press Enter to continue..."

echo ""
echo "4. WPA CONFIGURATION"
echo "-----------------------------------------"
cat /etc/wpa_supplicant.conf

echo ""
read -p "Press Enter to continue..."

echo ""
echo "5. SCAN FOR WIFI NETWORKS"
echo "-----------------------------------------"
iw dev wlan0 scan | grep SSID

echo ""
read -p "Press Enter to continue..."

echo ""
echo "6. CURRENT WIFI LINK"
echo "-----------------------------------------"
iw dev wlan0 link

echo ""
read -p "Press Enter to continue..."

echo ""
echo "7. START WPA SUPPLICANT"
echo "-----------------------------------------"
wpa_supplicant -B -i wlan0 -c /etc/wpa_supplicant.conf

sleep 5

echo ""
echo "Press Enter to continue..."
read

echo ""
echo "8. OBTAIN DHCP LEASE"
echo "-----------------------------------------"
udhcpc -i wlan0

sleep 5

echo ""
echo "Press Enter to continue..."
read

echo ""
echo "9. VERIFY ADDRESS"
echo "-----------------------------------------"
ip addr show wlan0

echo ""
echo "Press Enter to continue..."
read

echo ""
echo "10. VERIFY CONNECTIVITY"
echo "-----------------------------------------"

echo ""
echo "Ping Gateway/Internet"
ping -c 4 8.8.8.8

echo ""
echo "Press Enter to continue..."
read

echo ""
echo "11. VERIFY DNS"
echo "-----------------------------------------"

ping -c 4 google.com

echo ""
echo "Press Enter to continue..."
read

echo ""
echo "12. WPA FILES"
echo "-----------------------------------------"

find /etc -iname "*wifi*" -o -iname "*wpa*" -o -iname "*connman*"

echo ""
echo "Press Enter to continue..."
read

echo ""
echo "13. ENABLE WPA SUPPLICANT"
echo "-----------------------------------------"

systemctl is-enabled wpa_supplicant

echo ""
echo "If disabled:"
echo ""
echo "    systemctl enable wpa_supplicant"
echo ""
echo "or"
echo ""
echo "    systemctl enable wpa_supplicant@wlan0"
echo ""

echo ""
echo "DONE"
echo "========================================="
