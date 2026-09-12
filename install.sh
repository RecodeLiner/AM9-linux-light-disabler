#!/bin/sh
set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)

command -v gcc >/dev/null 2>&1 || {
    echo "Error: gcc is required"
    exit 1
}

gcc "$SCRIPT_DIR/fifine-am9-off.c" \
    -o "$SCRIPT_DIR/fifine-am9-off" \
    $(pkg-config --cflags --libs libusb-1.0)

sudo install -m 755 "$SCRIPT_DIR/fifine-am9-off" \
    /usr/local/bin/fifine-am9-off

sudo install -m 644 "$SCRIPT_DIR/fifine-am9.service" \
    /etc/systemd/system/fifine-am9.service

sudo install -m 644 "$SCRIPT_DIR/99-fifine-am9.rules" \
    /etc/udev/rules.d/99-fifine-am9.rules

sudo systemctl daemon-reload
sudo udevadm control --reload-rules

sudo systemctl restart fifine-am9.service || true

echo "Installed."
echo "Reconnect the FIFINE AM9 to test automatic lighting control."