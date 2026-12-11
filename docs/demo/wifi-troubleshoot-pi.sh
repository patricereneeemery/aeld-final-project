cat > wifi-troubleshoot.sh << 'EOF'
#!/bin/sh

pause() {
    echo ""
    echo "Press ENTER to continue..."
    read dummy < /dev/tty
}

clear

echo "========================================="
echo "WIFI TROUBLESHOOTING"
echo "========================================="
echo ""

pause

echo "1. ALL NETWORK INTERFACES"
echo "-----------------------------------------"
ip addr

pause

echo "2. WLAN0 STATUS"
echo "-----------------------------------------"
ip addr show wlan0

pause

echo "3. WIFI NETWORK DISCOVERY"
echo "-----------------------------------------"
echo ""
echo "If your SSID is missing here,"
echo "check the hotspot/router first."
echo ""

iw dev wlan0 scan | grep SSID

pause

echo "4. CURRENT ASSOCIATION STATUS"
echo "-----------------------------------------"

iw dev wlan0 link

pause

echo "5. WPA CONFIGURATION"
echo "-----------------------------------------"

if [ -f /etc/wpa_supplicant.conf ]; then
    cat /etc/wpa_supplicant.conf
else
    echo "/etc/wpa_supplicant.conf not found"
fi

pause

echo "6. WPA SUPPLICANT STATUS"
echo "-----------------------------------------"

systemctl status wpa_supplicant --no-pager 2>/dev/null || true

pause

echo "7. RESTART WPA SUPPLICANT"
echo "-----------------------------------------"

killall wpa_supplicant 2>/dev/null

wpa_supplicant -B \
    -i wlan0 \
    -c /etc/wpa_supplicant.conf

sleep 10

echo ""
echo "ASSOCIATION STATUS:"
echo ""

iw dev wlan0 link

pause

echo "8. DHCP REQUEST"
echo "-----------------------------------------"

udhcpc -i wlan0

pause

echo "9. VERIFY ADDRESS"
echo "-----------------------------------------"

ip addr show wlan0

pause

echo "10. VERIFY CONNECTIVITY"
echo "-----------------------------------------"

ping -c 4 8.8.8.8

pause

echo "11. VERIFY DNS"
echo "-----------------------------------------"

ping -c 4 google.com

echo ""
echo "========================================="
echo "COMPLETE"
echo "========================================="
EOF
