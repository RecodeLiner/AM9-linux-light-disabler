#!/bin/sh
set -eu

sudo systemctl stop fifine-am9.service 2>/dev/null || true
sudo rm -f /etc/systemd/system/fifine-am9.service
sudo rm -f /etc/udev/rules.d/99-fifine-am9.rules
sudo rm -f /usr/local/bin/fifine-am9-off

sudo systemctl daemon-reload
sudo udevadm control --reload-rules

echo "Uninstalled."