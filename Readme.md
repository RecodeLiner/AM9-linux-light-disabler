# FIFINE AM9 LINUX AUTO RGB DISABLER

Automatically disables the RGB lighting of the **FIFINE AM9** microphone when it is connected to a Linux system.

This project uses only standard Linux components:

* `udev` - detects the AM9 USB HID interface
* `systemd` - starts a one-shot service
* `libusb-1.0` - communicates with the USB HID device
* a small C utility - sends the lighting-off command

## Device

The FIFINE AM9 identifies as:

```text
Vendor ID:  3142
Product ID: a009
Manufacturer: MV-SILICON
Product: FIFINE AM9 Chat
```

The relevant HID interface is the vendor-specific interface used by the FIFINE software.

## How it works

When the AM9 is connected, the systemd service is `Type=oneshot`. It runs only when the device is connected, sends the command, and exits.

## Lighting command

The AM9 lighting protocol was identified by inspecting the official FIFINE Genie software.

The relevant plugin is:

```text
resources/app/dist/plugins/Feifan/AM9.js
```

The plugin defines:

```js
case 'lightSwitch':
  packet = [0x00, 0xa5, 0x5a, 0xfe, 0x02, 0x11, byte, 0x16];
```

With:

```text
byte = 0x00
```

the resulting report is:

```text
00 a5 5a fe 02 11 00 16
```

This command disables the AM9 lighting.

## Requirements

* Linux
* systemd
* udev
* GCC
* libusb-1.0 development files

### Arch Linux

```bash
sudo pacman -S gcc libusb usbutils
```

`usbutils` is useful for diagnostics but is **not required by the service itself**.

### Debian / Ubuntu

```bash
sudo apt install gcc libusb-1.0-0-dev
```

## Installation

Clone the repository and run:

```bash
./install.sh
```

The installer:

1. compiles `fifine-am9-off`;
2. installs it to `/usr/local/bin/`;
3. installs the systemd unit;
4. installs the udev rule;
5. reloads systemd and udev configuration.

Then disconnect and reconnect the AM9.

## Testing manually

With the AM9 connected:

```bash
sudo /usr/local/bin/fifine-am9-off
```

The RGB lighting should turn off immediately.

## Checking the automatic service

After reconnecting the microphone:

```bash
journalctl -u fifine-am9.service -n 20 --no-pager
```

Check the service:

```bash
systemctl status fifine-am9.service
```

After successful execution it is expected to show:

```text
Active: inactive (dead)
```

This is normal because the service is intentionally a one-shot service.

There is no process continuously running in the background.

## Checking udev

To observe the USB event:

```bash
sudo udevadm monitor --udev --property
```

Reconnect the AM9 and look for a `SUBSYSTEM=hidraw` `ACTION=add` event.

## Uninstallation

```bash
./uninstall.sh
```

This removes:

```text
/usr/local/bin/fifine-am9-off
/etc/systemd/system/fifine-am9.service
/etc/udev/rules.d/99-fifine-am9.rules
```