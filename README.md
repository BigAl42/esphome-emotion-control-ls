# Emotion Control L&S – ESPHome CC2500 Gateway

ESPHome custom component and config to control **Emotion Control L&S** RF lights (and compatible remotes) via a **CC2500** radio module and ESP8266/ESP32. Use a D1 mini (or similar) with a CC2500 breakout/shield as a bridge between Home Assistant and your lights.

## Features

- **Send (replay):** OFF, ON/toggle (CMD 0x01), Dim Up, Dim Down, and color temperature (warm/cold) via synthesized or replayed 14-byte frames.
- **Sniffer mode:** Capture remote traffic to learn your remote ID, channel, and Dim Up/Down command bytes; frames are stored for replay and optional NVS persistence.
- **Home Assistant:** Light entity with on/off, brightness, and color temperature; optional buttons and number for direct control.

## Hardware

- **MCU:** ESP8266 (e.g. D1 mini) or ESP32
- **Radio:** CC2500 (3.3 V only)
- **Wiring:** See [docs/hardware.md](docs/hardware.md) for the pin table (CC2500 ↔ D1 mini) and wiring notes. Photos of the CC2500, D1 mini, and the remote are in that doc ([wiring section](docs/hardware.md#cc2500-to-d1-mini-wiring), [Emotion Control remote section](docs/hardware.md#emotion-control-remote)).

## Quick start

1. **Clone** this repo (or add the `components/emotion_control_ls` folder to your ESPHome project).
2. **Secrets:** Create a `secrets.yaml` in the project root. Never commit `secrets.yaml` or `config.yaml`; both are in `.gitignore`. Required entries in `secrets.yaml`:
   - `wifi_ssid`, `wifi_password` – WiFi credentials
   - `api_encryption_key` – ESPHome API encryption key (e.g. from ESPHome dashboard)
   - `ota_password` – OTA update password (used for fallback AP as well if you reference it there)
3. **Config:** Copy [config.example.yaml](config.example.yaml) to `config.yaml` and adjust board, pins, and `emotion_control_ls` options. Set **`remote_id`** and **`channel`** to match your remote (use sniffer mode to discover them; see [docs/hardware.md](docs/hardware.md)). Optionally set `dim_up_cmd` / `dim_down_cmd` after capturing from the sniffer.
4. **Build & flash:**  
   `esphome run config.yaml --device /dev/cu.usbserial-XXXX`  
   (Replace with your serial port.)

## Sniffer mode

- Two sniffer options: **fixed channel** (listen on the configured `channel`) and **channel sweep** (cycle channels to find the remote’s channel). See [Operating modes and sniffer](docs/hardware.md#operating-modes-and-sniffer) in the hardware doc for how to enable and use them.
- Set `sniffer_mode: true` under `emotion_control_ls` to capture packets from your remote. Use the logs to see command bytes.
- The component stores and replays the last captured frame per command; for dimming and color temp, synthesis (e.g. `send_color_temp_b6`) can work without replay. Some lights may reject replayed frames (protocol-dependent). See [docs/hardware.md](docs/hardware.md) for frame format and troubleshooting.

## Project layout

- `components/emotion_control_ls/` – ESPHome custom component (C++ and Python).
- `config.yaml` – Main ESPHome configuration (use `!secret` for all secrets).
- `config.example.yaml` – Example config with no real credentials.
- `docs/hardware.md` – Wiring, frame format, sniffer, and troubleshooting.
- Optional: [qmd.md](qmd.md) for local search/indexing with [QMD](https://github.com/tobi/qmd) (Bun, `qmd embed`).

## Changelog

See [CHANGELOG.md](CHANGELOG.md) for version history.

## Disclaimer

**AI-generated code.** The code and documentation in this project were generated with the assistance of AI. They are provided as-is and have not been independently audited for correctness, security, or fitness for a particular purpose.

**Use at your own risk.** You use this software and any hardware you build with it at your own risk. The authors and contributors disclaim all liability for any damage to hardware, data loss, or other harm arising from the use of this project. Always double-check wiring (especially power and voltage) and test in a safe environment.

## License

[MIT](LICENSE).
