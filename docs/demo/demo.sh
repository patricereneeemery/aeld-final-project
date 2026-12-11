#!/bin/sh

clear

echo ""
echo "================================================="
echo "AESD FINAL PROJECT DEMONSTRATION"
echo "Patrice Emery"
echo "================================================="
echo ""
echo "Press ENTER to begin..."
read

clear

echo "SECTION 1 - SERVICE STATUS"
echo ""
echo "The AESD Monitor service starts automatically at boot."
echo ""
read

systemctl status aesd-monitor --no-pager

echo ""
read -p "Press Enter to continue..."

clear

echo "SECTION 2 - SYSTEM REST API"
echo ""
echo "This endpoint returns hostname, CPU, memory,"
echo "disk utilization, load and uptime."
echo ""
read

wget -O - http://127.0.0.1:8080/api/system

echo ""
read -p "Press Enter to continue..."

clear

echo "SECTION 3 - NETWORK REST API"
echo ""
echo "This endpoint returns interface status,"
echo "IP addresses and traffic statistics."
echo ""
read

curl http://127.0.0.1:8080/api/network

echo ""
read -p "Press Enter to continue..."

clear

echo "SECTION 4 - ALERT REST API"
echo ""
echo "This endpoint returns active alert status"
echo "and alert history."
echo ""
read

curl http://127.0.0.1:8080/api/alerts

echo ""
echo ""
echo "Highlight:"
echo "cpu_alert"
echo "memory_alert"
echo "disk_alert"
echo "load_alert"

echo ""
read -p "Press Enter to continue..."

clear

echo "SECTION 5 - DASHBOARD"

IP=$(hostname -I | awk '{print $1}')

echo ""
echo "Open browser to:"
echo ""
echo "http://${IP}:8080"
echo ""

echo "Show:"
echo "  * System Metrics"
echo "  * Network Status"
echo "  * Current Alert Status"
echo "  * Alert History"

echo ""
read -p "Press Enter to continue..."

clear

echo "SECTION 6 - YOCTO"

echo ""
echo "Optional command:"
echo ""
echo "bitbake-layers show-recipes | grep aesd"
echo ""

echo "Explain that custom BitBake recipes integrate"
echo "the monitoring service into the Yocto image."

echo ""
read -p "Press Enter for conclusion..."

clear

echo "CONCLUSION"

echo ""
echo "Technologies Demonstrated:"
echo ""
echo "  * C"
echo "  * POSIX Threads"
echo "  * Systemd"
echo "  * REST APIs"
echo "  * JavaScript"
echo "  * Yocto Linux"
echo ""
echo "Recent Enhancements:"
echo ""
echo "  * Load Average Monitoring"
echo "  * Active Alert Status"
echo "  * Dashboard Alert Visualization"
echo ""
echo "Future Enhancements:"
echo ""
echo "  * SQLite Persistence"
echo "  * Configurable Thresholds"
echo "  * Historical Metrics Storage"
echo ""
echo "Thank you."
echo ""
