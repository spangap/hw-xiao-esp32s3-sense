# hw-xiao-esp32s3-sense — board profile for the Seeed Studio XIAO ESP32S3 Sense

A config-only board straddle for the **Seeed Studio XIAO ESP32S3 Sense**. It
doesn't decide what the device *does* — it only describes the board so an app
can run on it. [`seccam`](../seccam) hard-requires it; any other XIAO-Sense app
can too.

The board is built around the **ESP32-S3R8**: 8 MB QIO flash and 8 MB *octal*
PSRAM. The **"Sense"** SKU adds the camera and the PDM microphone on its
expansion board (the plain XIAO ESP32S3 has neither). There is **no LoRa** on
this board.

## What's here

This straddle ships **zero firmware sources**. The whole board profile rides in
the `kconfig:` fragments of [`straddle.yaml`](straddle.yaml):

- **Memory** — 8 MB flash (`CONFIG_ESPTOOLPY_FLASHSIZE_8MB`) and octal-mode
  PSRAM (`CONFIG_SPIRAM_MODE_OCT`).
- **WiFi/lwIP into PSRAM** (`CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP`) — internal-
  DRAM relief for camera + bursty-video WiFi (see INTERNALS §1).
- **SD card** — values for `spangap-core`'s SDMMC driver: 1-bit slot, CLK on
  GPIO 7, CMD on 9, D0 on 8. These are *values* for symbols `spangap-core`
  owns, not new symbols.

A board straddle is **non-buildable**: it produces no image of its own, and a
`sdkconfig.defaults` here would be ignored — so the hardware profile must live
in `kconfig:` to reach a build. The only firmware artifact is an empty
`idf_component_register()` stub in [`esp-idf/CMakeLists.txt`](esp-idf/CMakeLists.txt),
present solely so the straddle is stageable.

There is **nothing to call**. When this straddle is staged into a build, its
fragments are merged automatically; `spangapInit()` then mounts the SD card on
its own because `CONFIG_SPANGAP_SDCARD` is set. No init hook, no bring-up.

## Pin map (XIAO ESP32S3 Sense)

The SD-card pins below are the ones this straddle sets; the camera and PDM-mic
pins are listed for reference but are **driven today by `seccam`**, not by this
straddle (see INTERNALS §1).

| signal | GPIO | | signal | GPIO |
|---|---|---|---|---|
| SD CLK | 7 | | Camera XCLK | 10 |
| SD CMD | 9 | | Camera SIOD (SDA) | 40 |
| SD D0 | 8 | | Camera SIOC (SCL) | 39 |
| Camera D0 (Y2) | 15 | | Camera PCLK | 13 |
| Camera D1 (Y3) | 17 | | Camera VSYNC | 38 |
| Camera D2 (Y4) | 18 | | Camera HREF | 47 |
| Camera D3 (Y5) | 16 | | PDM mic CLK | 42 |
| Camera D4 (Y6) | 14 | | PDM mic DATA | 41 |
| Camera D5 (Y7) | 12 | | Camera PWDN | — (not wired) |
| Camera D6 (Y8) | 11 | | Camera RESET | — (not wired) |
| Camera D7 (Y9) | 48 | | | |

The SD slot is wired **1-bit only** (D0); D1–D3 are not connected.

## Storage variables

This straddle declares **no** storage keys of its own. The SD-card behavior it
enables is configured through `CONFIG_SPANGAP_SDCARD_*` Kconfig, owned by
[`spangap-core`](../spangap-core) (`fs.cpp`); this board only supplies values.

## Dependencies

- [spangap-core](../spangap-core) — owns the `CONFIG_SPANGAP_SDCARD_*` symbols
  this board feeds, and mounts the card from `spangapInit()`.

## Read next

- [INTERNALS.md](INTERNALS.md) — every Kconfig fragment and value, the
  WiFi/lwIP-into-PSRAM rationale, and the pending camera/PDM HAL factor-out.
