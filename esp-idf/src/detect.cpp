/**
 * detect.cpp — is the hardware under this firmware a Seeed XIAO ESP32-S3 Sense?
 *
 * The board's one self-assertion. The Sense is the expansion board that carries
 * the DVP camera socket and the PDM mic, so the camera IS the anchor: a XIAO
 * whose camera sensor answers over SCCB is a Sense, and one whose doesn't isn't.
 *
 * See hw-lilygo-tdeck/esp-idf/src/detect.cpp for the contract both callers hold
 * it to, and detect_probe.h for why flashmon's detector carries a hand-kept copy
 * (as `detect_hw_xiao_esp32s3_sense`).
 *
 * Which sensor is in the socket is a fitting choice — OV2640, OV5640, GC2145 and
 * the rest all mount — so the model is logged and never tested.
 */
#include "detect_probe.h"

/* The DVP socket's SCCB pins and the sensor's master clock. */
#define DETECT_CAM_SIOD   40
#define DETECT_CAM_SIOC   39
#define DETECT_CAM_XCLK   10

extern "C" const char* detect_hw(void)
{
    /* 8 MB: the Sense expansion board mounts on the 8 MB module and not on the
     * 16 MB Plus, so the size alone rules the Plus out. */
    if (!detect_flash_mb(8)) return NULL;

    char model[16] = {0};
    if (!detect_camera(DETECT_CAM_SIOD, DETECT_CAM_SIOC, DETECT_CAM_XCLK, model)) {
        detect_dbg("no camera on the DVP socket — not a XIAO Sense");
        return NULL;
    }

    detect_found("hw_xiao_esp32s3_sense");
    return "hw-xiao-esp32s3-sense";
}
