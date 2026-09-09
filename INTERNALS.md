# hw-xiao-esp32s3-sense — internals

Maintainer reference for the Seeed XIAO ESP32S3 Sense board profile. The
[README](README.md) is the operator guide. This straddle is **config-only**: it
ships no firmware sources, so its entire contribution is the set of Kconfig
values below.

## 1. Everything this board sets or adds

### 1.1 Kconfig fragments

All values are supplied through `straddle.yaml`'s `kconfig:` block. A board
straddle is non-buildable, so a `sdkconfig.defaults` here would be ignored — the
profile must come in as `kconfig:` fragments to reach a build.

| symbol | value | owner | purpose |
|---|---|---|---|
| `CONFIG_ESPTOOLPY_FLASHSIZE_8MB` | `y` | IDF | 8 MB QIO flash (ESP32-S3R8). |
| `CONFIG_SPIRAM_MODE_OCT` | `y` | IDF | 8 MB octal-mode PSRAM. |
| `CONFIG_SPANGAP_MAX_FIRMWARE_KB` | `6144` | spangap-core | State floor at 6 MB: `app` gets ~5.2 MB below it, `/state` the top 2 MB. Unset, the floor is the whole container and there is **no `/state`**. |
| `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP` | `y` | IDF | Push WiFi/lwIP buffers into PSRAM (§1.2). |
| `CONFIG_SPANGAP_SDCARD` | `y` | spangap-core | Enable the SD-card mount. |
| `CONFIG_SPANGAP_SDCARD_BUS_SDMMC` | `y` | spangap-core | Use the SDMMC peripheral (not SPI). |
| `CONFIG_SPANGAP_SDCARD_PIN_CLK` | `7` | spangap-core | SDMMC CLK. |
| `CONFIG_SPANGAP_SDCARD_PIN_CMD` | `9` | spangap-core | SDMMC CMD. |
| `CONFIG_SPANGAP_SDCARD_PIN_D0` | `8` | spangap-core | SDMMC D0 (1-bit; D1–D3 unwired). |

The `CONFIG_SPANGAP_SDCARD_*` symbols are **defined by `spangap-core`** (its
`esp-idf/Kconfig`, consumed by `fs.cpp`). This board provides only values for
them; it never redefines them. `spangapInit()` calls `fs_mount_sd()`
automatically when `CONFIG_SPANGAP_SDCARD=y`, so no board code mounts the card.

### 1.2 WiFi/lwIP into PSRAM — the 0x101 pitfall

`CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` is the load-bearing fragment on this
board. `spangap-core` tunes WiFi for bursty video (`TX_BA_WIN=32`,
`DYNAMIC_TX_BUFFER_NUM=64`), which on the XIAO Sense claims most of the ~114 KB
of free internal SRAM once the radio comes up. That starves the DMA-only
internal pool: the SD card mounts fine before WiFi, but after `wifi_init` the
SDMMC read bounce buffer, the camera `lcd_cam` object, and similar allocations
fail with `ESP_ERR_NO_MEM` (0x101). Moving the WiFi/lwIP buffers to PSRAM frees
the internal pool while keeping the throughput tuning.

This is deliberately **per-board, not a `spangap-core` default**: a display
board such as the T-Deck has no internal headroom to spare and would starve
WiFi's internal-only static RX buffers if the same symbol were set globally.

### 1.3 The empty firmware component

[`esp-idf/CMakeLists.txt`](esp-idf/CMakeLists.txt) is a bare
`idf_component_register()` with no sources. Every staged straddle needs a
firmware component for the build system to pick up; this one exists only to
satisfy that, since the board's contribution is pure Kconfig.

## 2. Pending camera/PDM HAL factor-out (maintenance trap)

The camera and PDM-mic HAL for this board does **not** live here yet — it sits
in the consuming app at
[`seccam/esp-idf/main/Seeed_XIAO_ESP32S3_Sense.h`](../seccam/esp-idf/main/Seeed_XIAO_ESP32S3_Sense.h),
which defines the camera data/clock/sync pins and the PDM mic pins
(`CAMERA_MODEL_XIAO_ESP32S3`). When camera/audio straddles factor that HAL out,
those sources land here and this straddle stops being config-only.

**The trap:** that `seccam` header *also* hardcodes the SD-card pins
(`SD_MMC_CLK 7`, `SD_MMC_CMD 9`, `SD_MMC_D0 8`) — the same three pins this
straddle sets via `CONFIG_SPANGAP_SDCARD_PIN_*`. The SD pins are therefore
defined in two places today. They must stay in agreement; when the HAL is
factored out, fold the SD-pin definitions onto the single owner (this straddle's
Kconfig values) rather than leaving the duplicate in the app header.

Camera/PDM pins as defined in the `seccam` header, for reference:

| signal | GPIO | | signal | GPIO |
|---|---|---|---|---|
| XCLK | 10 | | D0 (Y2) | 15 |
| SIOD (SDA) | 40 | | D1 (Y3) | 17 |
| SIOC (SCL) | 39 | | D2 (Y4) | 18 |
| PCLK | 13 | | D3 (Y5) | 16 |
| VSYNC | 38 | | D4 (Y6) | 14 |
| HREF | 47 | | D5 (Y7) | 12 |
| PWDN | — (not wired) | | D6 (Y8) | 11 |
| RESET | — (not wired) | | D7 (Y9) | 48 |
| PDM CLK | 42 | | PDM DATA | 41 |
