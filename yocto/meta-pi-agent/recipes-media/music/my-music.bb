SUMMARY = "Optional local music library for Pi Agent MP3 Player"
DESCRIPTION = "Installs user-provided audio from MUSIC_SRC_DIR into /root/Music. \
If MUSIC_SRC_DIR is unset or empty, an empty /root/Music directory is installed \
and the image still builds."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

# Set this in conf/local.conf, for example:
#   MUSIC_SRC_DIR = "/home/you/Music/my-album"
#   IMAGE_INSTALL:append = " my-music"
MUSIC_SRC_DIR ?= ""

# No audio is fetched from the repository.
SRC_URI = ""
S = "${WORKDIR}"

ALLOW_EMPTY:${PN} = "1"

python __anonymous() {
    music_dir = d.getVar("MUSIC_SRC_DIR") or ""
    if music_dir:
        d.appendVarFlag("do_install", "file-checksums", " %s:True" % music_dir)
}

do_install() {
    install -d ${D}/root/Music

    if [ -n "${MUSIC_SRC_DIR}" ] && [ -d "${MUSIC_SRC_DIR}" ]; then
        find "${MUSIC_SRC_DIR}" -type f \( \
            -iname '*.flac' -o -iname '*.mp3' -o -iname '*.wav' -o \
            -iname '*.ogg' -o -iname '*.m4a' \
        \) -exec install -m 0644 {} ${D}/root/Music/ \;
    else
        bbnote "MUSIC_SRC_DIR is unset or not a directory; installing empty /root/Music"
    fi
}

FILES:${PN} = "/root /root/Music /root/Music/*"
