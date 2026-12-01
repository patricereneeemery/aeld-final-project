SUMMARY = "System and Device Health Monitoring Platform"

DESCRIPTION = "Embedded Linux monitoring platform providing system health monitoring, REST API services, alerting, logging, and dashboard visualization."

LICENSE = "MIT"

LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "git://github.com/patricereneeemery/aeld-final-project.git;protocol=https;branch=main"
SRC_URI += "file://aesd-monitor.service"

SRCREV = "${AUTOREV}"

S = "${WORKDIR}/git/applications/aesd-monitor"

inherit systemd

do_configure() {
    :
}

do_compile() {
    oe_runmake -C ${S}
}

do_install() {

    install -d ${D}${bindir}

    install -m 0755 \
        ${S}/aesd-monitor \
        ${D}${bindir}/aesd-monitor

    install -d \
        ${D}${systemd_system_unitdir}

    install -m 0644 \
        ${WORKDIR}/aesd-monitor.service \
        ${D}${systemd_system_unitdir}/aesd-monitor.service

    install -d \
        ${D}/usr/share/aesd-monitor/dashboard

    install -m 0644 \
        ${S}/dashboard/index.html \
        ${D}/usr/share/aesd-monitor/dashboard/

    install -m 0644 \
        ${S}/dashboard/style.css \
        ${D}/usr/share/aesd-monitor/dashboard/

    install -m 0644 \
        ${S}/dashboard/dashboard.js \
        ${D}/usr/share/aesd-monitor/dashboard/
}

FILES:${PN} += "\
    ${bindir}/aesd-monitor \
    ${systemd_system_unitdir}/aesd-monitor.service \
    /usr/share/aesd-monitor/dashboard/* \
"

SYSTEMD_SERVICE:${PN} = "aesd-monitor.service"

