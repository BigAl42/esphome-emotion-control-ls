# Emotion Control L&S Gateway – common commands
# CONFIG = ESPHome config file; DEVICE = serial port for run/logs (e.g. /dev/cu.usbserial-0001)

CONFIG = config.yaml
DEVICE = emotion-control-ls-gateway.local

.PHONY: help compile run flash logs config clean qmd-embed qmd-update qmd-status

help:
	@echo "Targets:"
	@echo "  help       - Show this help (default)"
	@echo "  compile    - Build firmware only (no flash)"
	@echo "  run        - Build and flash to device (set DEVICE=...)"
	@echo "  flash      - Alias for run"
	@echo "  logs       - Serial monitor (set DEVICE=...)"
	@echo "  config     - Validate and show config"
	@echo "  clean      - Remove .esphome build/cache"
	@echo "  qmd-embed  - Regenerate qmd embeddings"
	@echo "  qmd-update - Incremental qmd index update (changed files only)"
	@echo "  qmd-status - Show qmd collection status"
	@echo ""
	@echo "Example: make run DEVICE=/dev/cu.usbserial-0001"

compile:
	esphome compile $(CONFIG)

run:
	@[ -n "$(DEVICE)" ] || (echo "Error: DEVICE not set. Example: make run DEVICE=/dev/cu.usbserial-0001"; exit 1)
	esphome run $(CONFIG) --device $(DEVICE)

flash: run

logs:
	@[ -n "$(DEVICE)" ] || (echo "Error: DEVICE not set. Example: make logs DEVICE=/dev/cu.usbserial-0001"; exit 1)
	esphome logs $(CONFIG) --device $(DEVICE)

config:
	esphome config $(CONFIG)

clean:
	rm -rf .esphome

qmd-embed:
	qmd embed

qmd-update:
	qmd update

qmd-status:
	qmd status
