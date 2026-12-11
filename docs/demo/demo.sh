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

echo "================================================="
echo "SECTION 1 - SERVICE STATUS"
echo "================================================="
echo ""
echo "Narration:"
echo "The AESD Monitor service starts automatically"
echo "at boot and runs as a systemd service."
echo ""
echo "Press ENTER to show service status..."
read

systemctl status aesd-monitor --no-pager

echo ""
echo "Press ENTER when finished explaining..."
read

clear

echo "================================================="
echo "SECTION 2 - SYSTEM REST API"
echo "================================================="
echo ""
echo "Narration:"
echo "This endpoint returns hostname, CPU utilization,"
echo "memory utilization, disk utilization,"
echo "load average, and uptime."
echo ""
echo "Press ENTER to execute wget..."
read

wget -O - http://127.0.0.1:8080/api/system

echo ""
echo ""
echo "Press ENTER when finished explaining..."
read

clear

echo "================================================="
echo "SECTION 3 - NETWORK REST API"
echo "================================================="
echo ""
echo "Narration:"
echo "This endpoint returns interface status,"
echo "IP addresses, and network statistics."
echo ""
echo "Press ENTER to execute curl..."
read

curl http://127.0.0.1:8080/api/network

echo ""
echo ""
echo "Press ENTER when finished explaining..."
read

clear

echo "================================================="
echo "SECTION 4 - ALERT REST API"
echo "================================================="
echo ""
echo "Narration:"
echo "This endpoint returns active alert status"
echo "and alert history."
echo ""
echo "Press ENTER to execute curl..."
read

curl http://127.0.0.1:8080/api/alerts

echo ""
echo ""
echo "Point out:"
echo ""
echo "cpu_alert"
echo "memory_alert"
echo "disk_alert"
echo "load_alert"
echo ""
echo "Explain that threshold violations generate"
echo "alerts which are stored and displayed."
echo ""
echo "Press ENTER when finished explaining..."
read

clear

echo "================================================="
echo "SECTION 5 - DASHBOARD"
echo "================================================="
echo ""
echo "Open a browser and navigate to:"
echo ""

hostname -I | awk '{print "http://" $1 ":8080"}'

echo ""
echo "Narration:"
echo ""
echo "The dashboard consumes the REST APIs."
echo ""
echo "Show:"
echo "  - System Metrics"
echo "  - Network Status"
echo "  - Current Alert Status"
echo "  - Alert History"
echo ""
echo "Press ENTER when finished demonstrating..."
read

clear

echo "================================================="
echo "SECTION 6 - YOCTO INTEGRATION"
echo "================================================="
echo ""
echo "Narration:"
echo "The application is integrated into a custom"
echo "Yocto image through BitBake recipes."
echo ""
echo "Press ENTER to show Yocto integration..."
read

bitbake-layers show-recipes | grep aesd

echo ""
echo "Press ENTER when finished explaining..."
read

clear

echo "================================================="
echo "CONCLUSION"
echo "================================================="
echo ""
echo "This project demonstrates:"
echo ""
echo "  * C Programming"
echo "  * POSIX Threads"
echo "  * REST APIs"
echo "  * JavaScript Dashboard"
echo "  * Systemd Services"
echo "  * Yocto Linux"
echo "  * Alert Monitoring"
echo "  * Device Health Management"
echo ""
echo "Recent enhancements:"
echo ""
echo "  * Load Average Monitoring"
echo "  * Active Alert Status"
echo "  * Dashboard Alert Visualization"
echo ""
echo "Future enhancements:"
echo ""
echo "  * SQLite Alert Persistence"
echo "  * Configurable Thresholds"
echo "  * Historical Metrics Storage"
echo ""
echo "Thank you."
echo ""
