SUMMARY = "AESD Network Configuration"

LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI += "file://25-wlan0.network"

do_install() {
    install -d ${D}${sysconfdir}/systemd/network

    install -m 0644 ${WORKDIR}/25-wlan0.network \
        ${D}${sysconfdir}/systemd/network/25-wlan0.network
}

FILES:${PN} += " \
    ${sysconfdir}/systemd/network/25-wlan0.network \
"
