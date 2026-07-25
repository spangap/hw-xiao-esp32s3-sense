# hw-xiao-esp32s3-sense board HAL — Seeed XIAO ESP32S3 Sense. CONFIG-ONLY for now: the
# board's hardware profile (flash size, octal PSRAM, WiFi/lwIP memory relief,
# SD-card pins) is supplied entirely via straddle.yaml's kconfig: fragments, so
# this component ships no sources. It exists only so the straddle is stageable
# (every staged straddle needs a firmware component). When the camera/PDM-mic
# HAL is factored out of seccam, its sources would land here.
idf_component_register()
