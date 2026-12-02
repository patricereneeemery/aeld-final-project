# System Test Plan

## Project

Embedded System Monitoring and Device Health Management Service

---

# Purpose

This document defines the validation procedures used to verify correct operation of the completed monitoring platform on the target Raspberry Pi 4 deployment environment.

Testing verifies successful deployment and operation of:

- Yocto Integration
- Raspberry Pi Deployment
- systemd Service Integration
- Monitoring Engine
- TCP Monitoring Server
- Network Monitoring
- REST API Services
- Dashboard Interface
- Historical Logging
- Alert Framework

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

## Deployment Verification

Manifest Verification:

```text
aesd-monitor cortexa72 1.0
```

Build Verification:

```text
Attempted 4039 tasks
All succeeded
```

---

# Test Case 1 - Raspberry Pi Boot Validation

## Objective

Verify successful boot from the generated Yocto image.

## Procedure

1. Insert flashed SD card.
2. Connect keyboard, monitor, and Ethernet.
3. Apply power.
4. Login to the system.

## Validation Commands

```bash
uname -a
```

```bash
hostname
```

## Expected Result

- System boots successfully.
- Login prompt becomes available.
- No kernel panic occurs.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 2 - Application Installation Validation

## Objective

Verify monitoring application installation.

## Validation Commands

```bash
which aesd-monitor
```

```bash
find / -name aesd-monitor 2>/dev/null
```

## Expected Result

Application executable is installed and accessible.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 3 - systemd Service Validation

## Objective

Verify automatic startup and execution through systemd.

## Validation Commands

```bash
systemctl list-unit-files | grep aesd-monitor
```

```bash
systemctl status aesd-monitor
```

```bash
systemctl is-enabled aesd-monitor
```

## Expected Result

```text
active (running)
```

and

```text
enabled
```

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 4 - Monitoring Engine Validation

## Objective

Verify collection of system monitoring information.

## Metrics

- CPU Utilization
- Memory Utilization
- Disk Utilization
- Load Average
- System Uptime
- Hostname Information

## Expected Result

Monitoring metrics are collected correctly.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 5 - Network Monitoring Validation

## Objective

Verify collection of network monitoring information.

## Metrics

- Interface Status
- IP Address Information
- Connectivity Status
- RX Statistics
- TX Statistics

## Validation Commands

```bash
ip addr
```

```bash
ip route
```

```bash
ping -c 4 google.com
```

## Expected Result

Network information is collected and reported correctly.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 6 - TCP Monitoring Server Validation

## Objective

Verify TCP monitoring service functionality.

## Procedure

Connect to monitoring server using a client.

## Example Requests

```text
GET_CPU
GET_MEMORY
GET_DISK
GET_LOAD
GET_UPTIME
GET_STATUS
```

## Validation Commands

```bash
nc  
```

## Expected Result

Valid monitoring data is returned.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 7 - REST API Service Validation

## Objective

Verify REST API availability and operation.

## Validation Commands

```bash
curl http://localhost:8080/api/system
```

```bash
curl http://localhost:8080/api/cpu
```

```bash
curl http://localhost:8080/api/memory
```

```bash
curl http://localhost:8080/api/disk
```

```bash
curl http://localhost:8080/api/load
```

```bash
curl http://localhost:8080/api/uptime
```

```bash
curl http://localhost:8080/api/alerts
```

## Expected Result

All endpoints respond successfully and return valid JSON.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 8 - REST API Endpoint Verification

## Endpoint Matrix

| Endpoint | Verification |
|-----------|-------------|
| /api/system | ☐ Pass ☐ Fail |
| /api/cpu | ☐ Pass ☐ Fail |
| /api/memory | ☐ Pass ☐ Fail |
| /api/disk | ☐ Pass ☐ Fail |
| /api/load | ☐ Pass ☐ Fail |
| /api/uptime | ☐ Pass ☐ Fail |
| /api/alerts | ☐ Pass ☐ Fail |

---

## Endpoint Validation Procedures

### System Endpoint

```bash
curl http://localhost:8080/api/system
```

Expected Result:

- Valid JSON returned
- System information present

Result:

- [ ] Pass
- [ ] Fail

---

### CPU Endpoint

```bash
curl http://localhost:8080/api/cpu
```

Expected Result:

- CPU utilization data returned

Result:

- [ ] Pass
- [ ] Fail

---

### Memory Endpoint

```bash
curl http://localhost:8080/api/memory
```

Expected Result:

- Memory utilization data returned

Result:

- [ ] Pass
- [ ] Fail

---

### Disk Endpoint

```bash
curl http://localhost:8080/api/disk
```

Expected Result:

- Disk utilization data returned

Result:

- [ ] Pass
- [ ] Fail

---

### Load Endpoint

```bash
curl http://localhost:8080/api/load
```

Expected Result:

- Load average returned

Result:

- [ ] Pass
- [ ] Fail

---

### Uptime Endpoint

```bash
curl http://localhost:8080/api/uptime
```

Expected Result:

- System uptime returned

Result:

- [ ] Pass
- [ ] Fail

---

### Alerts Endpoint

```bash
curl http://localhost:8080/api/alerts
```

Expected Result:

- Alert status information returned

Result:

- [ ] Pass
- [ ] Fail

---

# Test Case 9 - Dashboard Validation

## Objective

Verify dashboard functionality.

## Procedure

Open dashboard in browser.

## Verify

- CPU Metrics Displayed
- Memory Metrics Displayed
- Disk Metrics Displayed
- Load Metrics Displayed
- Uptime Displayed
- Network Information Displayed
- Alert Information Displayed

## Expected Result

Dashboard loads successfully and displays current monitoring information.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 10 - Historical Logging Validation

## Objective

Verify logging functionality.

## Validation Commands

```bash
journalctl -u aesd-monitor
```

```bash
journalctl -u aesd-monitor -n 50
```

## Expected Result

Monitoring activity is logged successfully.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Case 11 - Alert Framework Validation

## Objective

Verify alert generation functionality.

## Procedure

Generate threshold conditions and monitor system response.

## Verify

- Alert generated
- Alert recorded
- Alert displayed
- Recovery notification generated (if applicable)

## Expected Result

Alert framework operates correctly.

## Result

- [ ] Pass
- [ ] Fail

Notes:

---

# Test Evidence Collection

## Screenshots

- [ ] Raspberry Pi boot screen
- [ ] Pi login prompt
- [ ] systemctl status aesd-monitor
- [ ] Dashboard screenshot
- [ ] REST API responses
- [ ] Alert verification
- [ ] Network monitoring verification

## Command Output Collection

- [ ] uname -a
- [ ] systemctl status aesd-monitor
- [ ] journalctl -u aesd-monitor
- [ ] curl endpoint responses

---

# Test Summary

| Test Case | Result |
|------------|---------|
| Raspberry Pi Boot | |
| Application Installation | |
| systemd Startup | |
| Monitoring Engine | |
| Network Monitoring | |
| TCP Service | |
| REST API Service | |
| REST API Endpoints | |
| Dashboard | |
| Historical Logging | |
| Alert Framework | |

---

# Final Validation

## Success Criteria

The project is considered successfully validated when:

- [ ] Raspberry Pi boots successfully
- [ ] Application installed successfully
- [ ] systemd service enabled
- [ ] systemd service running
- [ ] Monitoring metrics collected
- [ ] Network metrics collected
- [ ] TCP monitoring operational
- [ ] REST API operational
- [ ] Dashboard operational
- [ ] Historical logging operational
- [ ] Alert framework operational
- [ ] Test evidence collected
- [ ] Test summary completed

---

# Test Completion Verification

**Test Execution Date:** __________________

**Executed By:** Patrice Renee Emery

**Result:**

- [ ] PASS
- [ ] FAIL

## Verification Statement

The Embedded System Monitoring and Device Health Management Service has been tested against the procedures defined in this document. All required functionality has been validated and verified against project requirements.

**Tester Signature:** __________________
