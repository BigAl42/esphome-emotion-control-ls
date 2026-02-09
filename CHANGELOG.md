# Changelog

## [Unreleased]

- Default-Frames and color-temperature frames use the configured **`remote_id`** (no fixed 0x8A94 in the payload).
- Default frames (OFF, CMD 0x01, Dim Up/Down) are built at runtime with **`build_default_frame_()`**; trailer bytes unchanged (still the values from remote 0x8A94).
- `send_color_temp_b6` sets the remote ID in the frame from config.

## Initial release

- Custom component `emotion_control_ls`: CC2500 SPI transport for Emotion Control L&S RF
- Send (replay): OFF, CMD 0x01 (on/toggle), Dim Up, Dim Down; synthesized color temperature (CMD 0x50, b6)
- Sniffer mode: capture remote frames, persist replay frames in NVS, channel sweep option
- Light entity (on/off, brightness, color temp), template buttons and number
- Frame format: 14-byte payload, trailer in last two bytes; docs for wiring and sniffer
