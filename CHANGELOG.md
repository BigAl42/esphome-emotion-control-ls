# Changelog

## Initial release

- Custom component `emotion_control_ls`: CC2500 SPI transport for Emotion Control L&S RF
- Send (replay): OFF, CMD 0x01 (on/toggle), Dim Up, Dim Down; synthesized color temperature (CMD 0x50, b6)
- Sniffer mode: capture remote frames, persist replay frames in NVS, channel sweep option
- Light entity (on/off, brightness, color temp), template buttons and number
- Frame format: 14-byte payload, trailer in last two bytes; docs for wiring and sniffer
