# Sprint 3 System Integration Test Plan

## Objective

The objective of this test activity is to validate end-to-end integration of all major project components including:

- Raspberry Pi Deployment
- Yocto Integration
- systemd Service Startup
- Monitoring Engine
- TCP Monitoring Server
- REST API Services
- Dashboard Interface
- Alert Management
- Historical Logging
- Network Monitoring

Successful completion of this test plan verifies that all major system components operate correctly when deployed as an integrated platform.

---

# Test Environment

## Hardware

- Raspberry Pi 4
- MicroSD Card
- Ethernet Network Connection
- Keyboard and Display

## Software

- Yocto Project (Kirkstone)
- core-image-aesd
- aesd-monitor Version 1.0

## Deployment Artifact

```text
core-image-aesd-raspberrypi4-64.rootfs.wic.bz2
```

Manifest Verification:

```text
aesd-monitor cortexa72 1.0
```

---

# Test Case 1 - Raspberry Pi Boot Validation

## Objective

Verify successful boot from the generated Yocto image.

## Procedure

1. Flash generated image to SD card.
2. Insert SD card into Raspberry Pi.
3. Power on device.
4. Observe console output.

## Expected Result

- System boots successfully.
- Login prompt becomes available.
- No kernel panic occurs.

## Verification

```bash
uname -a
```

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 2 - Application Installation Validation

## Objective

Verify the monitoring application is installed on the target system.

## Procedure

Verify application existence.

## Commands

```bash
which aesd-monitor
```

## Expected Result

Application path is returned.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 3 - systemd Service Validation

## Objective

Verify automatic startup via systemd.

## Procedure

Check service status after boot.

## Commands

```bash
systemctl list-unit-files | grep aesd-monitor
```

```bash
systemctl status aesd-monitor
```

## Expected Result

```text
active (running)
```

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 4 - Monitoring Engine Validation

## Objective

Verify system monitoring functionality.

## Procedure

Validate collection of:

- CPU Utilization
- Memory Utilization
- Disk Utilization
- Load Average
- Uptime
- Hostname

## Expected Result

Monitoring data is successfully collected.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 5 - Network Monitoring Validation

## Objective

Verify network monitoring functionality.

## Procedure

Validate collection of:

- Interface Status
- IP Address Information
- Connectivity Status
- RX Statistics
- TX Statistics

## Expected Result

Network metrics are reported successfully.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 6 - TCP Monitoring Service Validation

## Objective

Verify operation of TCP monitoring server.

## Procedure

Connect a TCP client and submit requests.

## Example Requests

```text
GET_CPU
GET_MEMORY
GET_DISK
GET_LOAD
GET_UPTIME
GET_STATUS
```

## Expected Result

Valid monitoring data is returned.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 7 - REST API Validation

## Objective

Verify REST API functionality.

## Procedure

Query API endpoints.

## Example Endpoints

```text
/api/system
/api/cpu
/api/memory
/api/disk
/api/load
/api/uptime
/api/alerts
```

## Expected Result

Valid JSON responses returned.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 8 - Dashboard Validation

## Objective

Verify dashboard functionality.

## Procedure

Open dashboard in browser.

Verify display of:

- CPU Metrics
- Memory Metrics
- Disk Metrics
- Load Metrics
- Network Status
- Alert Information

## Expected Result

Dashboard loads successfully and displays current monitoring information.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 9 - Logging Validation

## Objective

Verify logging functionality.

## Procedure

Review application logs.

## Commands

```bash
journalctl -u aesd-monitor
```

## Expected Result

Monitoring activity is logged successfully.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 10 - Alert Framework Validation

## Objective

Verify alert generation functionality.

## Procedure

Generate threshold conditions and monitor produced alerts.

## Expected Result

Alert conditions are detected and reported.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

# Integration Test Summary

| Test Case | Result |
|-----------|---------|
| Raspberry Pi Boot | |
| Application Installation | |
| systemd Service | |
| Monitoring Engine | |
| Network Monitoring | |
| TCP Service | |
| REST API | |
| Dashboard | |
| Logging | |
| Alert Framework | |

---

# Definition of Done Verification

The following conditions must be satisfied prior to closure of this issue:

- [ ] Raspberry Pi image boots successfully
- [ ] aesd-monitor installed
- [ ] aesd-monitor service running
- [ ] System metrics collected
- [ ] Network metrics collected
- [ ] TCP monitoring operational
- [ ] REST API operational
- [ ] Dashboard operational
- [ ] Logging operational
- [ ] Alert framework operational
- [ ] Test evidence collected
- [ ] Integration test summary completed

## Verification Status

- [ ] Definition of Done Verified


# REST API Endpoint Validation
Additional Tests for Endpoint Verification 
## Objective

Verify that all implemented REST API endpoints respond correctly and return valid monitoring information.

---

## Endpoint Test Matrix

| Endpoint | Purpose | Result |
|-----------|-----------|---------|
| /api/system | Overall system information | ☐ Pass ☐ Fail |
| /api/cpu | CPU utilization metrics | ☐ Pass ☐ Fail |
| /api/memory | Memory utilization metrics | ☐ Pass ☐ Fail |
| /api/disk | Disk utilization metrics | ☐ Pass ☐ Fail |
| /api/load | System load average | ☐ Pass ☐ Fail |
| /api/uptime | System uptime | ☐ Pass ☐ Fail |
| /api/network | Network monitoring statistics | ☐ Pass ☐ Fail |
| /api/alerts | Active alert information | ☐ Pass ☐ Fail |

---

## Test Procedure

### Verify API Service Availability

```bash
curl http://localhost:8080/api/system
```

Expected Result:

- HTTP response received
- Valid JSON returned

---

### CPU Endpoint

```bash
curl http://localhost:8080/api/cpu
```

Expected Result:

```json
{
    "cpu_usage": ""
}
```

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

### Memory Endpoint

```bash
curl http://localhost:8080/api/memory
```

Expected Result:

```json
{
    "memory_usage": ""
}
```

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

### Disk Endpoint

```bash
curl http://localhost:8080/api/disk
```

Expected Result:

```json
{
    "disk_usage": ""
}
```

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

### Load Endpoint

```bash
curl http://localhost:8080/api/load
```

Expected Result:

```json
{
    "load_average": ""
}
```

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

### Uptime Endpoint

```bash
curl http://localhost:8080/api/uptime
```

Expected Result:

```json
{
    "uptime": ""
}
```

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

### Network Endpoint

```bash
curl http://localhost:8080/api/network
```

Expected Result:

JSON response includes:

- Interface
- IP Address
- RX Statistics
- TX Statistics
- Connectivity Status

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

### Alerts Endpoint

```bash
curl http://localhost:8080/api/alerts
```

Expected Result:

Current alert information returned.

Result:

- [ ] Pass
- [ ] Fail

Notes:

---

## Endpoint Testing Summary

- [ ] All REST API endpoints operational
- [ ] Valid JSON returned for all endpoints
- [ ] Endpoint responses match dashboard values
- [ ] No unexpected errors observed

