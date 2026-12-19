#include <stdio.h>
#include <stdint.h>
#include <libusb-1.0/libusb.h>

#define AM9_VID 0x3142
#define AM9_PID 0xA009
#define AM9_INTERFACE 4
#define USB_TIMEOUT_MS 1000

enum
{
    AM9_CMD_MIC_SWITCH = 0x01,
    AM9_CMD_LIGHT_SWITCH = 0x11
};

enum
{
    AM9_MIC_UNMUTED = 0x00,
    AM9_MIC_MUTED = 0x01
};

enum
{
    AM9_LIGHT_OFF = 0x00,
    AM9_LIGHT_ON = 0x01
};

static int am9_set(
    libusb_device_handle *dev,
    uint8_t command,
    uint8_t value)
{
    unsigned char report[] = {
        0x00,
        0xA5, 0x5A, 0xFE, 0x02,
        command,
        value,
        0x16};

    int result = libusb_control_transfer(
        dev,
        0x21,   /* Host-to-device | Class | Interface */
        0x09,   /* HID SET_REPORT */
        0x0200, /* Output report, ID 0 */
        AM9_INTERFACE,
        report,
        sizeof(report),
        USB_TIMEOUT_MS);

    if (result < 0)
    {
        fprintf(
            stderr,
            "AM9 command 0x%02X failed: %s\n",
            command,
            libusb_error_name(result));

        return result;
    }

    if (result != (int)sizeof(report))
    {
        fprintf(
            stderr,
            "AM9 command 0x%02X: short write (%d/%zu bytes)\n",
            command,
            result,
            sizeof(report));

        return LIBUSB_ERROR_IO;
    }

    return 0;
}

int main(void)
{
    libusb_context *ctx = NULL;
    libusb_device_handle *dev = NULL;
    int result;

    result = libusb_init(&ctx);
    if (result < 0)
    {
        fprintf(
            stderr,
            "libusb_init failed: %s\n",
            libusb_error_name(result));

        return 1;
    }

    dev = libusb_open_device_with_vid_pid(
        ctx,
        AM9_VID,
        AM9_PID);

    if (dev == NULL)
    {
        fprintf(stderr, "FIFINE AM9 not found\n");
        libusb_exit(ctx);
        return 1;
    }

    result = libusb_claim_interface(dev, AM9_INTERFACE);
    if (result < 0)
    {
        fprintf(
            stderr,
            "Failed to claim interface %d: %s\n",
            AM9_INTERFACE,
            libusb_error_name(result));

        libusb_close(dev);
        libusb_exit(ctx);
        return 1;
    }

    /*
     * FIFINE AM9 startup state:
     *
     * Microphone:
     *   00 A5 5A FE 02 01 01 16
     *
     * Lighting:
     *   00 A5 5A FE 02 11 00 16
     */

    result = am9_set(
        dev,
        AM9_CMD_MIC_SWITCH,
        AM9_MIC_MUTED);

    if (result < 0)
    {
        goto cleanup;
    }

    result = am9_set(
        dev,
        AM9_CMD_LIGHT_SWITCH,
        AM9_LIGHT_OFF);

cleanup:
{
    int release_result = libusb_release_interface(
        dev,
        AM9_INTERFACE);

    if (release_result < 0)
    {
        fprintf(
            stderr,
            "Failed to release interface %d: %s\n",
            AM9_INTERFACE,
            libusb_error_name(release_result));

        if (result == 0)
            result = release_result;
    }
}

    libusb_close(dev);
    libusb_exit(ctx);

    return result < 0 ? 1 : 0;
}
