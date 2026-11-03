Import("env")

board_config = env.BoardConfig()

board_config.update("build.hwids", [
    ["0x2e8a", "0x0003"] # Raspberry Pi Pico VID/PID (lol ignoring Pico 2)
])

board_config.update("build.usb_product", "Mini Hakkero")
board_config.update("vendor", "DoggySazHi")
