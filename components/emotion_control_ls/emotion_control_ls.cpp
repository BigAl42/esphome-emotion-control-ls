#include "emotion_control_ls.h"
#include "esphome/core/log.h"
#include "esphome/core/preferences.h"
#include <cstdio>
#include <cstring>

namespace esphome {
namespace emotion_control_ls {

static const char *const TAG = "emotion_control_ls";
static constexpr uint32_t SWEEP_INTERVAL_MS = 2500;

// Register values lifted from LIGHT_CFG in stigger/home-automation-hub (CC2500/CC1101)
// to match the Emotion Control L&S remotes.
static const uint8_t LIGHT_CFG[] = {
    0x02, 0x06,  // IOCFG0
    0x03, 0x07,
    0x04, 0xD3,  // SYNC1
    0x05, 0x91,  // SYNC0
    0x0B, 0x09,  // FSCTRL1
    0x0C, 0x00,
    0x0D, 0x5D,  // FREQ2
    0x0E, 0x93,  // FREQ1
    0x0F, 0xB1,  // FREQ0
    0x10, 0x2D,  // MDMCFG4
    0x11, 0x3B,  // MDMCFG3
    0x12, 0x73,  // MDMCFG2
    0x13, 0xA2,  // MDMCFG1
    0x14, 0xF8,
    // 0x0A, 0x10,  // CHANNR - Removed, now set explicitly from config.yaml
    0x15, 0x01,
    0x21, 0xB6,  // FREND1
    0x22, 0x10,
    0x16, 0x07,  // MCSM2
    0x17, 0x30,  // MCSM1
    0x18, 0x18,  // MCSM0
    0x19, 0x1D,  // FOCCFG
    0x1A, 0x1C,
    0x1B, 0xC7,  // AGCCTRL2
    0x1C, 0x00,
    0x1D, 0xB2,
    0x23, 0xEA,
    0x24, 0x0A,
    0x25, 0x00,  // FSCAL1
    0x26, 0x11,  // FSCAL0
    0x27, 0x41,
    0x28, 0x00,
    0x1E, 0x87,  // WOREVT1
    0x1F, 0x6B,  // WOREVT0
    0x20, 0xF8,  // WORCTRL
    0x29, 0x59,  // FSTEST
    0x2C, 0x88,  // TEST2
    0x2D, 0x31,  // TEST1
    0x2E, 0x0B,
    0x00, 0x29,  // IOCFG2
    0x07, 0x00,  // PKTCTRL1 (APPEND_STATUS off → 15 bytes per packet)
    0x08, 0x05,  // PKTCTRL0
    0x09, 0x01,  // ADDR
    0x06, 0xFF,  // PKTLEN
    0xFF         // terminator
};

// CC2500 RX FIFO: 0x0E + 14 payload when APPEND_STATUS off. See docs/hardware.md.
static constexpr size_t RX_PACKET_LEN = 15;

// Default frames are built at runtime with remote_id_ and build_default_frame_() when no replay
// is stored; trailer bytes are the same as for remote 0x8A94 (see docs/hardware.md).

// 14-byte blob for NVS persistence of replay frames (used with ESPPreferenceObject).
struct ReplayFramePref {
  uint8_t data[14];
};

void EmotionControlLSComponent::setup() {
  ESP_LOGCONFIG(TAG, "Setting up Emotion Control L&S CC2500 bridge (Send-Only Mode)...");

  this->spi_setup();
  delay(10);  // Give SPI bus time to stabilize

  if (this->gdo0_pin_ != nullptr) {
    this->gdo0_pin_->setup();
  }

  // Put chip in known state before reading PARTNUM/VERSION (Reset + SIDLE first)
  this->send_strobe_(CC2500_SRES);
  delay(10);
  this->send_strobe_(CC2500_SIDLE);
  delay(2);

  uint8_t partnum = 0;
  uint8_t version = 0;
  this->read_chip_id_burst_(&partnum, &version);
  ESP_LOGCONFIG(TAG, "CC2500 PARTNUM: 0x%02X, VERSION: 0x%02X", partnum, version);

  if (this->skip_chip_id_check_) {
    ESP_LOGCONFIG(TAG, "Chip ID check skipped (skip_chip_id_check enabled).");
  } else if ((partnum == 0x80 && (version == 0x04 || version == 0x0F || version == 0x03)) || (partnum == 0xF0 && version == 0x02)) {
    if (partnum == 0xF0 && version == 0x02) {
      ESP_LOGCONFIG(TAG, "Non-standard chip ID (0xF0/0x02) accepted – clone or variant.");
    } else if (partnum == 0x80 && (version == 0x0F || version == 0x03)) {
      ESP_LOGCONFIG(TAG, "Chip ID (0x80/0x%02X) accepted – alternate VERSION read.", version);
    }
  } else {
    ESP_LOGE(TAG, "CC2500 PARTNUM or VERSION mismatch! Expected (0x80, 0x04/0x03/0x0F) or (0xF0, 0x02). Got (0x%02X, 0x%02X).", partnum, version);
    ESP_LOGCONFIG(TAG, "Setup FAILED: CC2500 chip ID not accepted (PARTNUM=0x%02X VERSION=0x%02X). Use skip_chip_id_check: true to continue anyway.", partnum, version);
    this->mark_failed();
    return;
  }

  // Reset twice (matches typical CC2500 init sequences)
  this->reset_();
  this->reset_();

  // Poll for IDLE state after reset before continuing.
  uint8_t marcstate;
  int timeout_count = 0;
  do {
    marcstate = this->read_status_reg_(REG_MARCSTATE);
    delay(1);
    timeout_count++;
  } while (marcstate != MARCSTATE_IDLE && timeout_count < 500); // Increased timeout to 500ms
  
  if (marcstate != MARCSTATE_IDLE) {
    ESP_LOGW(TAG, "CC2500 did not enter IDLE state after reset! Current MARCSTATE: 0x%02X", marcstate);
  } else {
    ESP_LOGD(TAG, "MARCSTATE after reset: 0x%02X (IDLE)", marcstate);
  }

  // Flush RX FIFO after achieving IDLE state to clear any spurious data
  this->send_strobe_(CC2500_SFRX);
  delay(1); // Small delay after flushing

  // Log important registers BEFORE applying profile
  ESP_LOGD(TAG, "Registers BEFORE profile - IOCFG0: 0x%02X, MDMCFG2: 0x%02X, FREQ2: 0x%02X, CHANNR: 0x%02X, MARCSTATE: 0x%02X",
           this->read_config_reg_(REG_IOCFG0), this->read_config_reg_(REG_MDMCFG2), this->read_config_reg_(REG_FREQ2),
           this->read_config_reg_(REG_CHANNR), this->read_status_reg_(REG_MARCSTATE));

  // Apply Emotion-specific radio profile.
  this->apply_light_profile_();

  // Calibrate frequency synthesizer after applying profile
  this->send_strobe_(CC2500_SCAL);
  delay(1); // Small delay after calibration

  // Log MARCSTATE after applying profile and calibration
  ESP_LOGD(TAG, "MARCSTATE after applying profile and calibration: 0x%02X", this->read_status_reg_(REG_MARCSTATE));

  // Set output power
  this->write_reg_(REG_PATABLE, this->output_power_);

  // Explicitly set channel and address from config.yaml
  this->write_reg_(REG_CHANNR, this->channel_);
  this->write_reg_(REG_ADDR, (this->remote_id_ >> 8) & 0xFF); // Assuming remote_id is 16-bit, using MSB for ADDR

  // Load persisted replay frames from NVS (if any). Keys 0xEC01..0xEC04 are stable per-type.
  if (global_preferences != nullptr) {
    this->pref_replay_off_ = global_preferences->make_preference<ReplayFramePref>(0xEC01u);
    this->pref_replay_cmd01_ = global_preferences->make_preference<ReplayFramePref>(0xEC02u);
    this->pref_replay_dim_up_ = global_preferences->make_preference<ReplayFramePref>(0xEC03u);
    this->pref_replay_dim_down_ = global_preferences->make_preference<ReplayFramePref>(0xEC04u);
    ReplayFramePref loaded;
    if (this->pref_replay_off_.load(&loaded)) {
      memcpy(this->replay_off_, loaded.data, REPLAY_PAYLOAD_LEN);
      this->has_replay_off_ = true;
      ESP_LOGD(TAG, "Loaded persisted OFF replay frame from NVS");
    }
    if (this->pref_replay_cmd01_.load(&loaded)) {
      memcpy(this->replay_cmd01_, loaded.data, REPLAY_PAYLOAD_LEN);
      this->has_replay_cmd01_ = true;
      ESP_LOGD(TAG, "Loaded persisted CMD 0x01 replay frame from NVS");
    }
    if (this->pref_replay_dim_up_.load(&loaded)) {
      memcpy(this->replay_dim_up_, loaded.data, REPLAY_PAYLOAD_LEN);
      this->has_replay_dim_up_ = true;
      ESP_LOGD(TAG, "Loaded persisted Dim Up replay frame from NVS");
    }
    if (this->pref_replay_dim_down_.load(&loaded)) {
      memcpy(this->replay_dim_down_, loaded.data, REPLAY_PAYLOAD_LEN);
      this->has_replay_dim_down_ = true;
      ESP_LOGD(TAG, "Loaded persisted Dim Down replay frame from NVS");
    }
  }

  // Clean FIFOs are now handled in reset_() and after initial IDLE poll
  // this->send_strobe_(CC2500_SIDLE);
  // this->send_strobe_(CC2500_SFRX);
  // this->send_strobe_(CC2500_SFTX);

  if (this->sniffer_mode_) {
    this->send_strobe_(CC2500_SRX);
    ESP_LOGCONFIG(TAG, "Attempting to enter SNIFFER (RX) mode on channel 0x%02X and address 0x%02X.", this->channel_, (this->remote_id_ >> 8) & 0xFF);
    
    // Verify RX state
    timeout_count = 0;
    do {
      marcstate = this->read_status_reg_(REG_MARCSTATE);
      delay(1);
      timeout_count++;
    } while (marcstate != MARCSTATE_RX && timeout_count < 500); // Increased timeout to 500ms

    if (marcstate == MARCSTATE_RX) {
      ESP_LOGCONFIG(TAG, "Successfully entered SNIFFER (RX) mode. Final MARCSTATE: 0x%02X", marcstate);
    } else {
      ESP_LOGE(TAG, "Failed to enter SNIFFER (RX) mode! Final MARCSTATE: 0x%02X", marcstate);
    }
  } else {
    this->send_strobe_(CC2500_SIDLE);
    ESP_LOGCONFIG(TAG, "Starting in SEND-ONLY (IDLE) mode on channel 0x%02X and address 0x%02X. Final MARCSTATE: 0x%02X", this->channel_,
                  (this->remote_id_ >> 8) & 0xFF, this->read_status_reg_(REG_MARCSTATE));
  }

  ESP_LOGCONFIG(TAG, "Emotion Control L&S ready (channel 0x%02X, remote_id 0x%04X)", this->channel_,
                this->remote_id_);
}

void EmotionControlLSComponent::apply_light_profile_() {
  // Re-apply the sniffed register set to match the Emotion Control L&S remotes.
  ESP_LOGD(TAG, "Applying Emotion Control L&S radio profile...");
  for (size_t i = 0; i + 1 < sizeof(LIGHT_CFG); i += 2) {
    if (LIGHT_CFG[i] == 0xFF) {
      break;
    }
    this->write_reg_(LIGHT_CFG[i], LIGHT_CFG[i + 1]);
    ESP_LOGD(TAG, "  Wrote Reg 0x%02X = 0x%02X", LIGHT_CFG[i], LIGHT_CFG[i + 1]); // Changed to DEBUG for visibility
  }

  // Log important registers after applying profile
  ESP_LOGD(TAG, "Registers after profile - IOCFG0: 0x%02X, SYNC1: 0x%02X, SYNC0: 0x%02X, MDMCFG2: 0x%02X, MARCSTATE: 0x%02X",
           this->read_config_reg_(0x02), this->read_config_reg_(0x04), this->read_config_reg_(0x05), this->read_config_reg_(0x12),
           this->read_status_reg_(REG_MARCSTATE));
}

void EmotionControlLSComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "Emotion Control L&S (Send-Only):");
  LOG_PIN("  CS PIN: ", this->cs_);
  ESP_LOGCONFIG(TAG, "  Remote ID: 0x%04X", this->remote_id_);
  ESP_LOGCONFIG(TAG, "  Channel: 0x%02X", this->channel_);
  ESP_LOGCONFIG(TAG, "  Output power: %u", this->output_power_);
  ESP_LOGCONFIG(TAG, "  Repeats: %u", this->repeats_);
  ESP_LOGCONFIG(TAG, "  Repeat delay: %u ms", this->repeat_delay_ms_);
  if (this->sniffer_channel_sweep_) {
    ESP_LOGCONFIG(TAG, "  Sniffer channel sweep: enabled (max ch 0x%02X, interval %lu ms)", this->sweep_channel_max_, (unsigned long) SWEEP_INTERVAL_MS);
  }
  if (this->sniffer_mode_ && (this->has_replay_off_ || this->has_replay_cmd01_)) {
    ESP_LOGCONFIG(TAG, "  Replay: %s%s stored",
                  this->has_replay_off_ ? "OFF " : "",
                  this->has_replay_cmd01_ ? "CMD0x01" : "");
  }
}

void EmotionControlLSComponent::reset_() {
  delay(1); // Small delay for CS to settle

  ESP_LOGD(TAG, "Reset: Initial MARCSTATE: 0x%02X", this->read_status_reg_(REG_MARCSTATE));

  // Aggressive reset sequence
  this->send_strobe_(CC2500_SIDLE);
  delay(1);
  this->send_strobe_(CC2500_SRES);
  delay(10); // Increased delay after reset
  
  ESP_LOGD(TAG, "Reset: MARCSTATE after SRES (initial): 0x%02X", this->read_status_reg_(REG_MARCSTATE));

  // Poll for IDLE state after SRES
  uint8_t marcstate;
  int timeout_count = 0;
  do {
    marcstate = this->read_status_reg_(REG_MARCSTATE);
    delay(1);
    timeout_count++;
  } while (marcstate != MARCSTATE_IDLE && timeout_count < 500); // Wait up to 500ms for IDLE

  if (marcstate != MARCSTATE_IDLE) {
    ESP_LOGE(TAG, "Reset: CC2500 did not enter IDLE state after SRES! Current MARCSTATE: 0x%02X", marcstate);
  } else {
    ESP_LOGD(TAG, "Reset: Successfully entered IDLE state after SRES. MARCSTATE: 0x%02X", marcstate);
  }

  // Clear any residual data in FIFOs after reset to prevent overflow issues
  this->send_strobe_(CC2500_SFRX);
  delay(1);
  this->send_strobe_(CC2500_SFTX);
  delay(1);
}


uint8_t EmotionControlLSComponent::write_reg_(uint8_t address, uint8_t value) {
  this->enable();
  ESP_LOGVV(TAG, "write_reg_ - Enabling CS");
  this->write_byte(address);
  uint8_t result = this->transfer_byte(value);
  this->disable();
  ESP_LOGVV(TAG, "write_reg_ - Disabling CS");
  ESP_LOGVV(TAG, "Wrote Reg 0x%02X = 0x%02X", address, value);
  return result;
}

void EmotionControlLSComponent::write_reg_(uint8_t address, const uint8_t *data, uint8_t length) {
  this->enable();
  ESP_LOGVV(TAG, "write_reg_ (burst) - Enabling CS");
  this->write_byte(address);
  this->transfer_array(const_cast<uint8_t *>(data), length);
  this->disable();
  ESP_LOGVV(TAG, "write_reg_ (burst) - Disabling CS");
  ESP_LOGVV(TAG, "Wrote Reg 0x%02X (burst, %u bytes)", address, length);
}

void EmotionControlLSComponent::send_strobe_(uint8_t strobe) {
  this->enable();
  ESP_LOGVV(TAG, "send_strobe_ - Enabling CS");
  this->write_byte(strobe);
  this->disable();
  ESP_LOGVV(TAG, "send_strobe_ - Disabling CS");
  ESP_LOGVV(TAG, "Sent strobe 0x%02X", strobe);
}

// Read one CC2500 config register (address 0x00..0x2E). Use 0x80 | addr for read.
uint8_t EmotionControlLSComponent::read_config_reg_(uint8_t address) {
  this->enable();
  ESP_LOGVV(TAG, "read_config_reg_ - Enabling CS");
  this->write_byte(address | 0x80);  // Read single
  uint8_t result = this->transfer_byte(0x00);
  this->disable();
  ESP_LOGVV(TAG, "read_config_reg_ - Disabling CS");
  ESP_LOGVV(TAG, "Read CONFIG Reg 0x%02X = 0x%02X", address, result);
  return result;
}

// Read one CC2500 status register (e.g. REG_MARCSTATE, REG_RXBYTES). Use 0xC0 | addr.
uint8_t EmotionControlLSComponent::read_status_reg_(uint8_t address) {
  this->enable();
  ESP_LOGVV(TAG, "read_status_reg_ - Enabling CS");
  this->write_byte(0xC0 | address);  // Read status register
  uint8_t result = this->transfer_byte(0x00);
  this->disable();
  ESP_LOGVV(TAG, "read_status_reg_ - Disabling CS");
  ESP_LOGVV(TAG, "Read STATUS Reg 0x%02X = 0x%02X", address, result);
  return result;
}

void EmotionControlLSComponent::read_chip_id_burst_(uint8_t *partnum, uint8_t *version) {
  // Status registers 0x30/0x31 must be read one at a time (datasheet: no burst for status regs).
  this->enable();
  this->write_byte(0xC0 | REG_PARTNUM);  // Read status register 0x30
  *partnum = this->transfer_byte(0x00);   // One dummy byte clocks out PARTNUM
  this->disable();
  this->enable();
  this->write_byte(0xC0 | REG_VERSION);  // Read status register 0x31
  *version = this->transfer_byte(0x00);   // One dummy byte clocks out VERSION
  this->disable();
}

// Send one 14-byte payload (or shorter) over the air. repeat_override 0 = use config repeats_.
void EmotionControlLSComponent::send_frame_(const uint8_t *frame, size_t length, uint8_t repeat_override) {
  uint8_t n = (repeat_override != 0) ? repeat_override : this->repeats_;
  ESP_LOGD(TAG, "Sending frame (length=%zu, repeats=%u)", length, n);

  char hex_buf[96];  // 64 bytes * 3 + 1
  hex_buf[0] = '\0';
  for (size_t i = 0; i < length && i < 64; i++) {
    char tmp[4];
    sprintf(tmp, "%02X ", frame[i]);
    strcat(hex_buf, tmp);
  }
  ESP_LOGD(TAG, "Frame data: %s", hex_buf);

  for (uint8_t i = 0; i < n; i++) {
    ESP_LOGD(TAG, "Send attempt %u/%u", i + 1, n);

    this->send_strobe_(CC2500_SIDLE);
    delayMicroseconds(100);
    this->send_strobe_(CC2500_SFTX);
    delayMicroseconds(100);

    uint8_t state = this->read_status_reg_(REG_MARCSTATE);
    ESP_LOGD(TAG, "  MARCSTATE after SIDLE/SFTX: 0x%02X", state);

    // In variable length mode (PKTLEN=0xFF), first byte in TX FIFO is payload length.
    // Without this, 0x0E (byte 0 of frame) is interpreted as length 14 and only 14 bytes are sent.
    uint8_t tx_buf[65];
    if (length > 64) {
      ESP_LOGE(TAG, "  Frame too long (%zu), truncate to 64", length);
      length = 64;
    }
    tx_buf[0] = static_cast<uint8_t>(length);
    memcpy(tx_buf + 1, frame, length);

    // Log exact bytes written to TX FIFO so you can verify what we send (compare with RAW PACKET from sniffer)
    {
      size_t tx_len = length + 1;
      char tx_hex[65 * 3 + 1];
      tx_hex[0] = '\0';
      for (size_t k = 0; k < tx_len && k < sizeof(tx_buf); k++) {
        char t[4];
        sprintf(t, "%02X ", tx_buf[k]);
        strcat(tx_hex, t);
      }
      ESP_LOGI(TAG, "TX FIFO (%zu bytes): %s", tx_len, tx_hex);
    }

    this->enable();
    this->write_byte(REG_TXFIFO);
    this->transfer_array(tx_buf, length + 1);
    this->disable();

    ESP_LOGD(TAG, "  Wrote %zu bytes to TX FIFO (length byte + payload)", length + 1);

    this->send_strobe_(CC2500_STX);
    delayMicroseconds(100);

    state = this->read_status_reg_(REG_MARCSTATE);
    ESP_LOGD(TAG, "  MARCSTATE after STX: 0x%02X (expected 0x13=TX)", state);

    for (int j = 0; j < 200; j++) {
      state = this->read_status_reg_(REG_MARCSTATE);
      if (state != MARCSTATE_TX) {
        ESP_LOGD(TAG, "  TX completed, final MARCSTATE: 0x%02X", state);
        break;
      }
      delay(1);
    }

    if (i + 1 < n) {
      ESP_LOGD(TAG, "  Waiting %u ms before next repeat...", this->repeat_delay_ms_);
      delay(this->repeat_delay_ms_);
    }
  }

  this->send_strobe_(CC2500_SIDLE);
  if (this->sniffer_mode_) {
    this->send_strobe_(CC2500_SRX);
  }
  ESP_LOGD(TAG, "Frame send complete");
}

void EmotionControlLSComponent::build_default_frame_(uint8_t *frame, uint8_t cmd, uint8_t byte6,
                                                     uint8_t trailer13, uint8_t trailer14) const {
  frame[0] = 0x68;
  frame[1] = 0x04;
  frame[2] = (this->remote_id_ >> 8) & 0xFF;
  frame[3] = this->remote_id_ & 0xFF;
  frame[4] = cmd;
  frame[5] = byte6;
  for (int i = 6; i <= 11; i++) {
    frame[i] = 0;
  }
  frame[12] = trailer13;
  frame[13] = trailer14;
}

void EmotionControlLSComponent::send_replay_off() {
  const uint8_t *frame;
  uint8_t default_frame[REPLAY_PAYLOAD_LEN];
  if (this->has_replay_off_) {
    frame = this->replay_off_;
    ESP_LOGI(TAG, "=== REPLAY last OFF (14 payload bytes) ===");
  } else {
    ESP_LOGI(TAG, "Using default OFF frame (no replay stored)");
    this->build_default_frame_(default_frame, 0x02, 0x00, 0x18, 0x16);
    frame = default_frame;
  }
  this->send_frame_(frame, REPLAY_PAYLOAD_LEN);
}

void EmotionControlLSComponent::send_replay_cmd01() {
  const uint8_t *frame;
  uint8_t default_frame[REPLAY_PAYLOAD_LEN];
  if (this->has_replay_cmd01_) {
    frame = this->replay_cmd01_;
    ESP_LOGI(TAG, "=== REPLAY last CMD 0x01 (14 payload bytes) ===");
  } else {
    ESP_LOGI(TAG, "Using default CMD 0x01 frame (no replay stored)");
    this->build_default_frame_(default_frame, 0x01, 0x62, 0x79, 0x16);
    frame = default_frame;
  }
  this->send_frame_(frame, REPLAY_PAYLOAD_LEN);
}

// Toggle: send OFF if we assume on, else send CMD 0x01 (on). No radio feedback.
void EmotionControlLSComponent::send_replay_toggle() {
  if (this->assumed_light_on_) {
    this->send_replay_off();
    this->assumed_light_on_ = false;
  } else {
    this->send_replay_cmd01();
    this->assumed_light_on_ = true;
  }
}

void EmotionControlLSComponent::send_replay_dim_up() {
  const uint8_t *frame;
  uint8_t default_frame[REPLAY_PAYLOAD_LEN];
  if (this->has_replay_dim_up_) {
    frame = this->replay_dim_up_;
    ESP_LOGI(TAG, "=== REPLAY Dim Up (14 payload bytes) ===");
  } else {
    ESP_LOGI(TAG, "Using default Dim Up frame (CMD 0x11)");
    this->build_default_frame_(default_frame, 0x11, 0x00, 0x0B, 0x16);
    frame = default_frame;
  }
  // 1 repeat = one step per button press (like remote)
  this->send_frame_(frame, REPLAY_PAYLOAD_LEN, 1);
}

void EmotionControlLSComponent::send_replay_dim_down() {
  const uint8_t *frame;
  uint8_t default_frame[REPLAY_PAYLOAD_LEN];
  if (this->has_replay_dim_down_) {
    frame = this->replay_dim_down_;
    ESP_LOGI(TAG, "=== REPLAY Dim Down (14 payload bytes) ===");
  } else {
    ESP_LOGI(TAG, "Using default Dim Down frame (CMD 0x21)");
    this->build_default_frame_(default_frame, 0x21, 0x00, 0x3B, 0x16);
    frame = default_frame;
  }
  // 1 repeat = one step per button press (like remote)
  this->send_frame_(frame, REPLAY_PAYLOAD_LEN, 1);
}

void EmotionControlLSComponent::send_color_temp_b6(uint8_t b6) {
  // CMD 0x50 (ON), byte 6 = color value (0 = warm, 255 = cold).
  // From sniffer log: b13 = b6 XOR 0x4A, b14 = 0x16 (remote checksum/trailer).
  uint8_t b13 = b6 ^ 0x4A;
  uint8_t frame[REPLAY_PAYLOAD_LEN] = {
      0x68, 0x04,
      static_cast<uint8_t>((this->remote_id_ >> 8) & 0xFF),
      static_cast<uint8_t>(this->remote_id_ & 0xFF),
      0x50, b6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, b13, 0x16
  };
  ESP_LOGI(TAG, "Color temp b6=%u (0=warm, 255=cold) trailer b13=0x%02X", (unsigned) b6, b13);
  this->send_frame_(frame, REPLAY_PAYLOAD_LEN, 0);  // 0 = use config repeats_
}

void EmotionControlLSComponent::loop() {
  if (!this->sniffer_mode_) {
    return; // Only sniff in sniffer mode
  }

  // Optional channel sweep: cycle through channels and log RSSI/RXBYTES to find remote's channel
  if (this->sniffer_channel_sweep_) {
    uint32_t now = millis();
    if (now - this->last_sweep_millis_ >= SWEEP_INTERVAL_MS) {
      this->last_sweep_millis_ = now;
      this->write_reg_(REG_CHANNR, this->sweep_channel_index_);
      this->send_strobe_(CC2500_SRX);
      delay(5);
      uint8_t rssi = this->read_status_reg_(REG_RSSI);
      uint8_t rxbytes = this->read_status_reg_(REG_RXBYTES);
      ESP_LOGI(TAG, "Sweep ch=0x%02X RSSI=0x%02X RXBYTES=0x%02X", this->sweep_channel_index_, rssi, rxbytes);
      this->sweep_channel_index_++;
      if (this->sweep_channel_index_ >= this->sweep_channel_max_) {
        this->sweep_channel_index_ = 0;
      }
    }
  }

  // If GDO0 is provided, use it as a quick gate to avoid polling RXBYTES constantly.
  // IOCFG0 in the profile is set to 0x06, which asserts around sync/packet activity.
  if (this->gdo0_pin_ != nullptr && !this->gdo0_pin_->digital_read()) {
    return;
  }

  this->sniffer_loop_count_++;

  uint8_t marcstate_before = this->read_status_reg_(REG_MARCSTATE);
  uint8_t lqi_val = this->read_status_reg_(REG_LQI);
  uint8_t rssi_val = this->read_status_reg_(REG_RSSI);

  // If chip is not in RX (e.g. MARCSTATE 0x00 = Sleep), try to re-enter RX.
  if (marcstate_before != MARCSTATE_RX && marcstate_before != MARCSTATE_RXFIFO_OVERFLOW) {
    this->send_strobe_(CC2500_SRX);
    if (this->sniffer_loop_count_ % 100 == 1) {
      ESP_LOGW(TAG, "MARCSTATE 0x%02X (not RX), re-entering RX. RXBYTES=0x%02X", marcstate_before, this->read_status_reg_(REG_RXBYTES));
    }
    return;
  }

  uint8_t rx_bytes_reg = this->read_status_reg_(REG_RXBYTES);
  // Throttle per-loop debug log to avoid blocking (Components should block for at most 30 ms).
  if (this->sniffer_loop_count_ % 200 == 0) {
    ESP_LOGD(TAG, "Sniffer poll - MARCSTATE: 0x%02X, LQI: 0x%02X, RSSI: 0x%02X, RXBYTES: 0x%02X", marcstate_before, lqi_val, rssi_val, rx_bytes_reg);
  }
  if ((rx_bytes_reg & 0x7F) == 0) {
    return;
  }

  if (rx_bytes_reg & 0x80) { // RX FIFO overflow
    ESP_LOGW(TAG, "RX FIFO overflow! Flushing RX FIFO. MARCSTATE: 0x%02X, LQI: 0x%02X, RSSI: 0x%02X", marcstate_before, lqi_val, rssi_val);
    this->send_strobe_(CC2500_SFRX);
    // SFRX may leave the radio out of RX; re-enter RX to keep sniffing.
    this->send_strobe_(CC2500_SRX);
    return;
  }

  uint8_t rx_bytes = rx_bytes_reg & 0x7F;
  if (rx_bytes > 64) { // Packet too long for buffer (max 64 bytes for CC2500 FIFO)
    ESP_LOGW(TAG, "Packet size (%u bytes) exceeds buffer capacity (64 bytes). Flushing RX FIFO.", rx_bytes);
    this->send_strobe_(CC2500_SFRX);
    this->send_strobe_(CC2500_SRX);
    return;
  }

  uint8_t rx_buffer[64];
  memset(rx_buffer, 0, sizeof(rx_buffer));

  // Read the packet from RX FIFO in burst mode
  this->enable();
  this->write_byte(REG_RXFIFO);  // Read burst, no auto-increment
  this->transfer_array(const_cast<uint8_t *>(rx_buffer), rx_bytes);
  this->disable();

  // Read LQI and RSSI after receiving packet
  uint8_t lqi_after = this->read_status_reg_(REG_LQI);
  uint8_t rssi_after = this->read_status_reg_(REG_RSSI);

  // Clear RX FIFO after reading
  this->send_strobe_(CC2500_SFRX);

  // Avoid variable-length arrays (toolchains differ); max FIFO is 64 bytes.
  char hex_buf[64 * 3 + 1];
  hex_buf[0] = '\0';
  for (size_t i = 0; i < rx_bytes; i++) {
    char tmp[4];
    sprintf(tmp, "%02X ", rx_buffer[i]);
    strcat(hex_buf, tmp);
  }

  ESP_LOGI(TAG, "RAW PACKET (%u bytes) - LQI: 0x%02X, RSSI: 0x%02X: %s", rx_bytes, lqi_after, rssi_after, hex_buf);

  // Parse 15-byte packets; magic 0x0E 0x68 0x04 identifies Emotion Control frames.
  for (size_t offset = 0; offset + RX_PACKET_LEN <= rx_bytes; offset += RX_PACKET_LEN) {
    if (rx_buffer[offset] == 0x0E && rx_buffer[offset + 1] == 0x68 && rx_buffer[offset + 2] == 0x04) {
      uint16_t rid = (static_cast<uint16_t>(rx_buffer[offset + 3]) << 8) | rx_buffer[offset + 4];
      uint8_t cmd = rx_buffer[offset + 5];
      if (cmd == 0x02) {
        ESP_LOGI(TAG, "Emotion Control: OFF (remote 0x%04X)", rid);
      } else if (cmd == 0x50) {
        ESP_LOGI(TAG, "Emotion Control: ON (remote 0x%04X)", rid);
      } else if (cmd == 0x01) {
        ESP_LOGI(TAG, "Emotion Control: CMD 0x01 (remote 0x%04X)", rid);
      } else if (cmd == this->dim_up_cmd_ && this->dim_up_cmd_ != 0xFF) {
        ESP_LOGI(TAG, "Emotion Control: Dim Up CMD 0x%02X (remote 0x%04X)", cmd, rid);
      } else if (cmd == this->dim_down_cmd_ && this->dim_down_cmd_ != 0xFF) {
        ESP_LOGI(TAG, "Emotion Control: Dim Down CMD 0x%02X (remote 0x%04X)", cmd, rid);
      } else {
        // Unknown command: log full payload so user can set dim_up_cmd/dim_down_cmd in yaml
        ESP_LOGI(TAG, "Emotion Control: unknown CMD 0x%02X (remote 0x%04X) - set dim_up_cmd/dim_down_cmd in yaml to capture", cmd, rid);
        char pay_hex[14 * 3 + 1];
        pay_hex[0] = '\0';
        for (size_t i = 0; i < REPLAY_PAYLOAD_LEN; i++) {
          char t[4];
          sprintf(t, "%02X ", rx_buffer[offset + 1 + i]);
          strcat(pay_hex, t);
        }
        ESP_LOGI(TAG, "  14-byte payload: %s", pay_hex);
      }
      if (rid == this->remote_id_) {
        // Store 14 payload bytes (FIFO 1..14) for replay and persist to NVS.
        if (cmd == 0x02) {
          memcpy(this->replay_off_, &rx_buffer[offset + 1], REPLAY_PAYLOAD_LEN);
          this->has_replay_off_ = true;
          ESP_LOGD(TAG, "Replay buffer updated for OFF");
          ReplayFramePref to_save;
          memcpy(to_save.data, this->replay_off_, REPLAY_PAYLOAD_LEN);
          this->pref_replay_off_.save(&to_save);
        } else if (cmd == 0x01) {
          memcpy(this->replay_cmd01_, &rx_buffer[offset + 1], REPLAY_PAYLOAD_LEN);
          this->has_replay_cmd01_ = true;
          ESP_LOGD(TAG, "Replay buffer updated for CMD 0x01");
          ReplayFramePref to_save;
          memcpy(to_save.data, this->replay_cmd01_, REPLAY_PAYLOAD_LEN);
          this->pref_replay_cmd01_.save(&to_save);
        } else if (cmd == this->dim_up_cmd_ && this->dim_up_cmd_ != 0xFF) {
          memcpy(this->replay_dim_up_, &rx_buffer[offset + 1], REPLAY_PAYLOAD_LEN);
          this->has_replay_dim_up_ = true;
          ESP_LOGD(TAG, "Replay buffer updated for Dim Up");
          ReplayFramePref to_save;
          memcpy(to_save.data, this->replay_dim_up_, REPLAY_PAYLOAD_LEN);
          this->pref_replay_dim_up_.save(&to_save);
        } else if (cmd == this->dim_down_cmd_ && this->dim_down_cmd_ != 0xFF) {
          memcpy(this->replay_dim_down_, &rx_buffer[offset + 1], REPLAY_PAYLOAD_LEN);
          this->has_replay_dim_down_ = true;
          ESP_LOGD(TAG, "Replay buffer updated for Dim Down");
          ReplayFramePref to_save;
          memcpy(to_save.data, this->replay_dim_down_, REPLAY_PAYLOAD_LEN);
          this->pref_replay_dim_down_.save(&to_save);
        }
      }
    }
  }

  // Re-enter RX mode if we left it (e.g. after a bad packet or overflow)
  uint8_t marcstate_after = this->read_status_reg_(REG_MARCSTATE);
  if (marcstate_after != MARCSTATE_RX && marcstate_after != MARCSTATE_RXFIFO_OVERFLOW) {
    ESP_LOGD(TAG, "CC2500 not in RX state (MARCSTATE=0x%02X), re-entering RX.", marcstate_after);
    this->send_strobe_(CC2500_SRX);
  }
}

}  // namespace emotion_control_ls
}  // namespace esphome