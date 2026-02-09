#pragma once

#include "esphome/core/component.h"
#include "esphome/core/gpio.h"
#include "esphome/core/preferences.h"
#include "esphome/components/spi/spi.h"

namespace esphome {
namespace emotion_control_ls {

// Lightweight CC2500 transport tuned for Emotion Control L&S packets.
class EmotionControlLSComponent : public Component,
                                  public spi::SPIDevice<spi::BIT_ORDER_MSB_FIRST, spi::CLOCK_POLARITY_LOW,
                                                        spi::CLOCK_PHASE_LEADING, spi::DATA_RATE_2MHZ> {
 public:
  void setup() override;
  void dump_config() override;
  void loop() override;

  // Public send API: replay captured frames or synthesized color-temp frames.
  void send_replay_off();
  void send_replay_cmd01();
  void send_replay_toggle();
  void send_replay_dim_up();
  void send_replay_dim_down();
  void send_color_temp_b6(uint8_t b6);

  void set_gdo0_pin(InternalGPIOPin *pin) { gdo0_pin_ = pin; }

  void set_repeats(uint8_t repeats) { repeats_ = repeats; }
  void set_repeat_delay(uint16_t repeat_delay_ms) { repeat_delay_ms_ = repeat_delay_ms; }
  void set_output_power(uint8_t output_power) { output_power_ = output_power; }
  void set_remote_id(uint16_t remote_id) { remote_id_ = remote_id; }
  void set_channel(uint8_t channel) { channel_ = channel; }
  void set_sniffer_mode(bool sniffer_mode) { sniffer_mode_ = sniffer_mode; }
  void set_sniffer_channel_sweep(bool v) { sniffer_channel_sweep_ = v; }
  void set_sweep_channel_max(uint8_t v) { sweep_channel_max_ = v; }
  void set_skip_chip_id_check(bool v) { skip_chip_id_check_ = v; }
  void set_dim_up_cmd(uint8_t cmd) { dim_up_cmd_ = cmd; }
  void set_dim_down_cmd(uint8_t cmd) { dim_down_cmd_ = cmd; }

 protected:
  bool sniffer_mode_{false};
  bool sniffer_channel_sweep_{false};
  uint8_t sweep_channel_max_{32};
  uint8_t sweep_channel_index_{0};
  uint32_t last_sweep_millis_{0};
  bool skip_chip_id_check_{false};
  InternalGPIOPin *gdo0_pin_{nullptr};
  uint32_t sniffer_loop_count_{0};  // throttle debug log; re-enter RX when not in RX
  static constexpr size_t REPLAY_PAYLOAD_LEN = 14;
  uint8_t replay_off_[REPLAY_PAYLOAD_LEN]{};
  uint8_t replay_cmd01_[REPLAY_PAYLOAD_LEN]{};
  bool has_replay_off_{false};
  bool has_replay_cmd01_{false};
  ESPPreferenceObject pref_replay_off_;
  ESPPreferenceObject pref_replay_cmd01_;
  ESPPreferenceObject pref_replay_dim_up_;
  ESPPreferenceObject pref_replay_dim_down_;
  uint8_t dim_up_cmd_{0xFF};    // 0xFF = not configured, set in yaml after sniffer shows cmd byte
  uint8_t dim_down_cmd_{0xFF};
  uint8_t replay_dim_up_[REPLAY_PAYLOAD_LEN]{};
  uint8_t replay_dim_down_[REPLAY_PAYLOAD_LEN]{};
  bool has_replay_dim_up_{false};
  bool has_replay_dim_down_{false};
  bool assumed_light_on_{false};  // Tracks on/off for send_replay_toggle() when no feedback.
  void apply_light_profile_();
  void send_frame_(const uint8_t *frame, size_t length, uint8_t repeat_override = 0);  // 0 = use repeats_
  void build_default_frame_(uint8_t *frame, uint8_t cmd, uint8_t byte6,
                           uint8_t trailer13, uint8_t trailer14) const;

  void reset_();
  uint8_t write_reg_(uint8_t address, uint8_t value);
  void write_reg_(uint8_t address, const uint8_t *data, uint8_t length);
  void send_strobe_(uint8_t strobe);
  // CC2500 has two read types: config 0x80|addr, status 0xC0|addr.
  uint8_t read_config_reg_(uint8_t address);
  uint8_t read_status_reg_(uint8_t address);
  void read_chip_id_burst_(uint8_t *partnum, uint8_t *version);

  uint8_t repeats_{3};
  uint16_t repeat_delay_ms_{10};
  uint8_t output_power_{0xFF};
  uint16_t remote_id_{0x6804};  // Default from stigger
  uint8_t channel_{0x10};       // Default from stigger

  // CC2500 command strobes
  static constexpr uint8_t CC2500_SRES = 0x30;
  static constexpr uint8_t CC2500_SIDLE = 0x36;
  static constexpr uint8_t CC2500_SRX = 0x34;
  static constexpr uint8_t CC2500_STX = 0x35;
  static constexpr uint8_t CC2500_SFRX = 0x3A;
  static constexpr uint8_t CC2500_SFTX = 0x3B;
  static constexpr uint8_t CC2500_SCAL = 0x33; // Calibrate frequency synthesizer

  // CC2500 registers
  static constexpr uint8_t REG_PATABLE = 0x3E;
  static constexpr uint8_t REG_ADDR = 0x09;
  static constexpr uint8_t REG_CHANNR = 0x0A;
  static constexpr uint8_t REG_TXFIFO = 0x7F;  // 0x3F | 0x40 (Burst Write)
  static constexpr uint8_t REG_RXFIFO = 0xFF;  // 0x3F | 0xC0 (Burst Read)
  static constexpr uint8_t REG_MARCSTATE = 0x35;
  static constexpr uint8_t REG_PKTSTATUS = 0x38;
  static constexpr uint8_t REG_RXBYTES = 0x3B;
  static constexpr uint8_t REG_IOCFG0 = 0x02;
  static constexpr uint8_t REG_MDMCFG2 = 0x12;
  static constexpr uint8_t REG_FREQ2 = 0x0D;
  static constexpr uint8_t REG_LQI = 0x3A;
  static constexpr uint8_t REG_RSSI = 0x34;
  static constexpr uint8_t REG_PARTNUM = 0x30; // Part number, should be 0x80 for CC2500
  static constexpr uint8_t REG_VERSION = 0x31; // Version number, should be 0x04 for CC2500
  
  // MARCSTATE values
  static constexpr uint8_t MARCSTATE_IDLE = 0x01;
  static constexpr uint8_t MARCSTATE_RX = 0x0D;
  static constexpr uint8_t MARCSTATE_TX = 0x13;
  static constexpr uint8_t MARCSTATE_RXFIFO_OVERFLOW = 0x11;
};

}  // namespace emotion_control_ls
}  // namespace esphome

