"""ESPHome Emotion Control L&S component: CC2500-based bridge for L&S remote control lights."""

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import pins
from esphome.components import spi
from esphome.const import CONF_ID

DEPENDENCIES = ["spi"]

CONF_GDO0_PIN = "gdo0_pin"
CONF_OUTPUT_POWER = "output_power"
CONF_REPEATS = "repeats"
CONF_REPEAT_DELAY = "repeat_delay_ms"
CONF_REMOTE_ID = "remote_id"
CONF_CHANNEL = "channel"
CONF_SNIFFER_MODE = "sniffer_mode"
CONF_SNIFFER_CHANNEL_SWEEP = "sniffer_channel_sweep"
CONF_SWEEP_CHANNEL_MAX = "sweep_channel_max"
CONF_SKIP_CHIP_ID_CHECK = "skip_chip_id_check"
CONF_DIM_UP_CMD = "dim_up_cmd"
CONF_DIM_DOWN_CMD = "dim_down_cmd"

emotion_ns = cg.esphome_ns.namespace("emotion_control_ls")

EmotionControlLSComponent = emotion_ns.class_("EmotionControlLSComponent", cg.Component, spi.SPIDevice)

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(EmotionControlLSComponent),
            cv.Optional(CONF_GDO0_PIN): pins.internal_gpio_input_pin_schema,
            cv.Optional(CONF_OUTPUT_POWER, default=0xFF): cv.uint8_t,
            cv.Optional(CONF_REPEATS, default=3): cv.positive_int,
            cv.Optional(CONF_REPEAT_DELAY, default=10): cv.positive_int,
            cv.Optional(CONF_REMOTE_ID, default=0x6804): cv.uint16_t,
            cv.Optional(CONF_CHANNEL, default=0x10): cv.uint8_t,
            cv.Optional(CONF_SNIFFER_MODE, default=False): cv.boolean,
            cv.Optional(CONF_SNIFFER_CHANNEL_SWEEP, default=False): cv.boolean,
            cv.Optional(CONF_SWEEP_CHANNEL_MAX, default=32): cv.uint8_t,
            cv.Optional(CONF_SKIP_CHIP_ID_CHECK, default=False): cv.boolean,
            cv.Optional(CONF_DIM_UP_CMD): cv.uint8_t,
            cv.Optional(CONF_DIM_DOWN_CMD): cv.uint8_t,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(spi.spi_device_schema(cs_pin_required=True))
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])

    if CONF_GDO0_PIN in config:
        pin = await cg.gpio_pin_expression(config[CONF_GDO0_PIN])
        cg.add(var.set_gdo0_pin(pin))

    if CONF_OUTPUT_POWER in config:
        cg.add(var.set_output_power(config[CONF_OUTPUT_POWER]))

    cg.add(var.set_repeats(config[CONF_REPEATS]))
    cg.add(var.set_repeat_delay(config[CONF_REPEAT_DELAY]))
    cg.add(var.set_remote_id(config[CONF_REMOTE_ID]))
    cg.add(var.set_channel(config[CONF_CHANNEL]))
    cg.add(var.set_sniffer_mode(config[CONF_SNIFFER_MODE]))
    cg.add(var.set_sniffer_channel_sweep(config.get(CONF_SNIFFER_CHANNEL_SWEEP, False)))
    cg.add(var.set_sweep_channel_max(config.get(CONF_SWEEP_CHANNEL_MAX, 32)))

    if config.get(CONF_SKIP_CHIP_ID_CHECK, False):
        cg.add(var.set_skip_chip_id_check(True))

    if CONF_DIM_UP_CMD in config:
        cg.add(var.set_dim_up_cmd(config[CONF_DIM_UP_CMD]))
    if CONF_DIM_DOWN_CMD in config:
        cg.add(var.set_dim_down_cmd(config[CONF_DIM_DOWN_CMD]))

    await cg.register_component(var, config)
    await spi.register_spi_device(var, config)

