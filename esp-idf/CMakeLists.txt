# hw-xiao-esp32s3-sense board HAL — Seeed XIAO ESP32S3 Sense. Almost config-only: the
# board's hardware profile (flash size, octal PSRAM, WiFi/lwIP memory relief,
# SD-card pins) is supplied entirely via straddle.yaml's kconfig: fragments. The
# one source it does ship is its self-assertion — detect_hw(), which spangapConfirmBoard()
# calls from serviceRunStart(), before the first onStart(), to confirm the image is on the board it was
# built for. When the camera/PDM-mic HAL is factored out of seccam, its sources
# would land here too.
include(${CMAKE_CURRENT_LIST_DIR}/spangap_requires.cmake)
idf_component_register(
    SRCS
        "src/detect.cpp"
        ${SPANGAP_CONDITIONAL_SRCS}
    INCLUDE_DIRS ${SPANGAP_CONDITIONAL_INCLUDE_DIRS}
    REQUIRES
        ${SPANGAP_REQUIRES}
        driver
)
