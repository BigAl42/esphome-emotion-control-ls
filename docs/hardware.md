# Hardware and sniffer guide (Emotion Control L&S)

This document covers **wiring** the CC2500 radio to a D1 mini (or similar), **operating modes** (send-only vs. sniffer, including channel sweep), **what you see in the logs** when sniffing, the **frame format**, and **troubleshooting** (no packets, chip ID, replay issues). You can use it to get the hardware running, capture your remote’s traffic for replay, and fix common issues.

---

## CC2500 to D1 mini wiring

Use 3.3 V only. Wire the CC2500 module to the D1 mini (ESP8266) as follows:

| CC2500 | D1 mini pin | ESP8266 GPIO | Notes |
|--------|-------------|--------------|-------|
| GND    | G           | GND          | Common ground |
| VDD    | 3V3         | 3V3          | Power input (do **not** use 5 V) |
| SI     | D7          | GPIO13       | SPI MOSI |
| SO     | D6          | GPIO12       | SPI MISO |
| SCLK   | D5          | GPIO14       | SPI CLK |
| CSn    | D8          | GPIO15       | Chip select |
| GDO2   | D1          | GPIO5        | Optional, used for RX interrupt |
| GDO0   | A0          | A0           | Optional, for temperature sensor (not used) |

![CC2500 module](images/CC2500.jpeg)  
*CC2500 2.4 GHz module*

![D1 mini board](images/D1mini.jpeg)  
*ESP8266 D1 mini*

Keep antenna trace clear of metal and avoid long wires to reduce loss. If you use a shield board, match its pinout with the table above. You can add your own wiring photo or diagram as `images/wiring.png` or `images/wiring.jpg` and link it here if desired.

---

## Emotion Control remote

The photos below show a typical Emotion Control L&S remote for identification and comparison with your own device.

![Emotion Control remote (front)](images/emotion_control_remote-front.jpeg)  
*Emotion Control remote (front)*

![Emotion Control remote (back)](images/emotion_control_remote-back.jpeg)  
*Emotion Control remote (back)*

![Emotion Control remote (electronic)](images/emotion_control_remote-electronic.jpeg)  
*Emotion Control remote (electronic)*

---

## Operating modes and sniffer

The component can run in **send-only** mode (normal use) or in **sniffer** mode (capture remote traffic). Within sniffer mode you can listen on a **fixed channel** or use **channel sweep** to find the remote’s channel.

### Send-only (`sniffer_mode: false`)

- The device **only sends** (replay or synthesized frames). It does not listen for packets.
- Use this after you have set up your remote ID, channel, and (if needed) Dim Up/Down command bytes. This is the normal mode for daily use with Home Assistant.

### Sniffer, fixed channel (`sniffer_mode: true`, `sniffer_channel_sweep: false`)

- The device **listens** on the `channel` set in YAML (e.g. `0x10`).
- In the logs you get: **RAW PACKET** (hex), **Emotion Control: OFF / ON / CMD 0x01 / Dim Up/Down** (or “unknown CMD …” with payload), . Captured frames are stored for replay and (if configured) persisted in NVS.
- **Use this** to learn your remote ID, see command bytes, capture OFF/ON/CMD 0x01 and Dim Up/Down for replay, 
### Sniffer with channel sweep (`sniffer_mode: true`, `sniffer_channel_sweep: true`)

- The device **cycles through channels** (0 to `sweep_channel_max - 1`) every 2.5 s and logs **RSSI** and **RXBYTES** per channel.
- Log line format: `Sweep ch=0x… RSSI=0x… RXBYTES=0x…`. When you see **RXBYTES > 0** on a channel while pressing the remote, that channel is likely the one your remote uses; set `channel` in YAML to that value and (optionally) turn off sweep for stable capture.
- **Use this** when you get **no packets** on the default channel (e.g. 0x10) and need to discover which channel your remote uses.

### Sniffer-related YAML options

| Option | Default | Effect |
|--------|---------|--------|
| `sniffer_mode` | `false` | `true` = listen and capture; `false` = send-only. |
| `sniffer_channel_sweep` | `false` | `true` = cycle channels and log RSSI/RXBYTES (only when `sniffer_mode: true`). |
| `sweep_channel_max` | `32` | Max channel index for sweep (channels 0x00 … sweep_channel_max-1). |

### What you see in the logs (sniffer)

- **RAW PACKET (N bytes)** – Hex dump of the received packet (length + payload). Lets you verify that the radio is receiving.
- **Emotion Control: OFF (remote 0x…)** / **ON** / **CMD 0x01** / **Dim Up CMD 0x…** / **Dim Down CMD 0x…** – Recognized command and remote ID. Confirms the frame format and your remote.
- **Emotion Control: unknown CMD 0xXX (remote 0x…) - set dim_up_cmd/dim_down_cmd in yaml to capture** – Unknown command byte; the next line shows the 14-byte payload (hex). Add `dim_up_cmd` / `dim_down_cmd` in YAML with the shown byte(s), re-flash, and press Dim Up/Down again to store those frames.

---

### ESPHome sniffer: no RX despite radio activity

If `sniffer_mode: true` is set and you **see no packets** even though the remote is transmitting, a common mistake is **reading the wrong register type**:

- **Config registers** (e.g. `IOCFG0`, `MDMCFG2`, `FREQ2`, `CHANNR`) are read with `0x80 | addr`
- **Status registers** (e.g. `MARCSTATE`, `RXBYTES`, `RSSI`, `LQI`, `PKTSTATUS`) are read with `0xC0 | addr`

In the logs, a working RX path is typically indicated by:

- **MARCSTATE** (radio state) going to **0x0D** (RX) after `SRX`
- **RXBYTES** (status) going > 0 when packets are in the **FIFO** (receive buffer; overflow bit is `0x80`)

### Channel and frequency

The **reference firmware** (stigger/home-automation-hub) uses **CHANNR = 0x10** (channel 16) for Emotion Control L&S. If you get no packets despite short range, try **`channel: 0x10`** in YAML first (the component default is already 0x10).

- **`channel`** in YAML is the CC2500 **CHANNR** (channel register) value (0x00–0xFF). The actual frequency is base frequency (FREQ2/1/0 in LIGHT_CFG) plus channel offset; channel spacing is defined by the modem config (LIGHT_CFG, e.g. MDMCFG0/1).
- With different hardware variants the remote may use another channel; then enable **sniffer channel sweep** (`sniffer_channel_sweep: true`, e.g. `sweep_channel_max: 32`) to cycle the channel every 2.5 s and log RSSI/RXBYTES so you can see which channel the remote uses.

### Chip ID (PARTNUM / VERSION)

The component uses **MSB-first SPI** (CC2500 default). Accepted chip IDs are **(0x80, 0x04)**, **(0x80, 0x03)**, **(0x80, 0x0F)** (alternate VERSION reads), and **(0xF0, 0x02)** (some clones/variants). For other unknown module IDs, set **`skip_chip_id_check: true`** under `emotion_control_ls` to let setup continue; the radio may still work.

### emotion_control_ls "marked FAILED: unspecified"

If the component fails at startup with **`emotion_control_ls is marked FAILED: unspecified`**, the cause is almost always the chip ID check. Look in the config output for a line like **"Setup FAILED: CC2500 chip ID not accepted (PARTNUM=0x… VERSION=0x…)"** – that shows the read values. Set **`skip_chip_id_check: true`** under `emotion_control_ls` to let setup continue so you can test sniffer/RX; the radio may still work with non-standard IDs.

### Emotion Control frame format (ON/OFF)

Frames are **15 bytes in the FIFO** (the radio’s packet buffer: length byte 0x0E + 14 payload bytes) for both TX and sniffer. Only the 14 payload bytes (FIFO indices 1–14) are used for sending.

**Protocol (14 payload bytes):**

| Byte(s) | Meaning |
|--------|--------|
| 0 | 0x0E (length/fixed) |
| 1–2 | 0x68 0x04 (constant type/header) |
| 3–4 | Remote ID (MSB, LSB), e.g. 0x8A 0x94 |
| 5 | Command: **0x02 = OFF**, **0x50 = ON**, **0x01** (often with toggle remotes) |
| 6–12 | Payload: OFF = 0x00…; for remote 0x8A94 ON/0x01 often byte6 = **0x62**, byte12 for 0x01 = 0x79 |
| 13–14 | Trailer (last two payload bytes = FIFO 13, 14; remote-specific, may change per button press) |

**CC2500 RX FIFO (variable length):** The first byte 0x0E means **14 payload bytes** (length = payload only, no length byte). With **APPEND_STATUS off** (PKTCTRL1), each packet is **15 bytes** in the FIFO (0x0E + 14 payload), no appended RSSI/LQI status bytes. The last two payload bytes (FIFO indices 13 and 14) are remote-specific and may change per button press.

**Example remote 0x8A94:** OFF = bytes 13–14 `18 16`, ON = `28 16`, CMD 0x01 = `79 16`; byte 6 for ON/0x01 = 0x62. The trailer bytes (FIFO 13, 14) are not a simple XOR over the first 13 bytes; they are remote-specific. With a typical toggle remote the device sends 0x50 (ON), 0x02 (OFF), and 0x01; trailer and sometimes byte 6 vary. **Replaying a captured frame** may be rejected by the light if it validates the trailer; captured frames are still used as templates for sending.

Default frames and color-temperature frames use the **`remote_id`** from your YAML configuration; the trailer bytes of the default frames are still those of remote 0x8A94. If the light does not respond, use sniffer mode to capture frames from your remote and store them for replay.

#### Light does not respond to sent frames

Some lights accept only certain or up-to-date frames (protocol-dependent). If the light does not respond to sent frames, only physically triggering the remote (e.g. via relay) or further protocol analysis may help.

#### Dim Up / Dim Down: finding packet info

Remotes with step dimmer buttons (“Up” and “Down”) send additional command bytes (byte 5 in the frame). To get packet info and build replay frames:

1. **Run sniffer:** `esphome run config.yaml --device /dev/cu.usbserial-…` (with `sniffer_mode: true`).
2. **Press Dim buttons:** Press **Dim Up** once and **Dim Down** once on the remote.
3. **Check log:** You’ll see lines like  
   `Emotion Control: unknown CMD 0xXX (remote 0x8A94) - set dim_up_cmd/dim_down_cmd in yaml to capture`  
   and the **14-byte payload** (hex) for each packet. Note the **CMD bytes** (0xXX) for Up and Down.
4. **Update config.yaml:** Under `emotion_control_ls` add:
   - `dim_up_cmd: 0xXX` (the CMD byte that appeared for Dim Up)
   - `dim_down_cmd: 0xYY` (the CMD byte for Dim Down)
5. **Re-flash** and start the sniffer again. When you press Dim Up/Dim Down again, those frames will be stored in the replay buffers and in NVS.
6. **Use buttons:** The “Dim Up” and “Dim Down” buttons in the dashboard will then send the stored frames (replay).

**Frame format:** Same as ON/OFF: 15 bytes in FIFO (0x0E + 14 payload). Byte 5 of payload = command (0x02 = OFF, 0x01 = toggle/on, 0x50 = ON, plus your Dim bytes). The last two payload bytes (FIFO 13, 14) are often constant per command type; replay may still work depending on the light.

#### Color temperature (CMD 0x50)

For remotes with a warm/cold slider, the remote sends **CMD 0x50**; **byte 6 (b6)** is the color value (0 = warm, 255 = cold). The trailer bytes are: **b13 = b6 XOR 0x4A**, **b14 = 0x16**. Frames for any b6 value can be synthesized without replay.

In Home Assistant the **Light “Light (Emotion)”** appears with switch, brightness, and color temperature sliders. It is wired via two template outputs: brightness controls on/off (`send_replay_off` / `send_replay_cmd01`), color temperature calls `send_color_temp_b6` with the same formula (b13 = b6 XOR 0x4A, b14 = 0x16). The “Warm White” / “Cold White” buttons and the number “Color (0–255)” remain available.
