#include <stdio.h>
#include <libusb-1.0/libusb.h>

#define VID 0x3142
#define PID 0xa009
#define INTERFACE 4

int main(void)
{
    libusb_context *ctx = NULL;
    libusb_device_handle *dev = NULL;

    int r = libusb_init(&ctx);
    if (r < 0) {
        fprintf(stderr, "libusb_init: %s\n", libusb_error_name(r));
        return 1;
    }

    dev = libusb_open_device_with_vid_pid(ctx, VID, PID);
    if (!dev) {
        fprintf(stderr, "FIFINE AM9 not found\n");
        libusb_exit(ctx);
        return 1;
    }

    /*
     * HID SET_REPORT on interface 4.
     *
     * Protocol discovered from FIFINE Genie AM9.js:
     *
     * 00 a5 5a fe 02 11 00 16
     *
     * 0x11 = lightSwitch
     * 0x00 = off
     */

    unsigned char report[] = {
        0x00,
        0xa5, 0x5a, 0xfe, 0x02,
        0x11, 0x00, 0x16
    };

    r = libusb_control_transfer(
        dev,
        0x21,       /* Host-to-device | Class | Interface */
        0x09,       /* SET_REPORT */
        0x0200,     /* Output report, ID 0 */
        INTERFACE,
        report,
        sizeof(report),
        1000
    );

    if (r < 0) {
        fprintf(stderr, "SET_REPORT: %s\n", libusb_error_name(r));
        libusb_close(dev);
        libusb_exit(ctx);
        return 1;
    }

    libusb_close(dev);
    libusb_exit(ctx);

    return 0;
}