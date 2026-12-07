# Security and crypto — emotion_control_gateway

Data class **F**.

| Asset | Exposure | TLS / crypto | Secrets |
|-------|----------|--------------|---------|
| Gateway HTTP API | LAN | optional TLS on reverse proxy | `secrets.yaml` (gitignored) |
| ESPHome entities | LAN | API key / native encryption | per ESPHome docs |

Rotate API keys in `secrets.yaml` on compromise; never commit secrets files.