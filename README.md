# ESP32 Audio Hub

An ESPHome-based network audio player for ESP32-S3 with a PCM5102A DAC.

## Features
- Sendspin / Music Assistant, including Spotify playback through Music Assistant (not a standalone Spotify Connect implementation)
- Standalone HTTP/HTTPS web radio, editable stations, ICY metadata when available
- DLNA browser and renderer, automatic track advancement, queue and artwork
- 10-band stereo EQ, preamp, balance, bass boost, presets and persistent L/R channel swap
- Browser-based control on port 8192; ESPHome diagnostics on port 80

## Hardware
ESP32-S3 DevKitC-1, 16 MB flash, 8 MB octal PSRAM; PCM5102A I2S DAC.

| ESP32-S3 | DAC |
|---|---|
| GPIO21 | BCK |
| GPIO47 | LCK / LRCK |
| GPIO38 | DIN |
| GND | GND / SCK for compatible three-wire modules |

Power and mute wiring depend on the DAC breakout. Verify its documentation and voltage requirements before connecting power.

## Installation
Target ESPHome **2026.11.1** with ESP-IDF. The DSP linker hook depends on this version; newer versions are not validated.

Copy esp32-streamer.yaml and components/ into your ESPHome configuration directory. Merge the keys from secrets.example.yaml into your own secrets.yaml, choosing a unique fallback AP password. Validate, build and install via ESPHome. Open http://DEVICE_IP:8192/ on your LAN.

## Security and limitations
The custom web interface and diagnostic interface are unauthenticated. Use only on a trusted LAN; do not expose ports or DLNA services to the internet. OTA configuration is also not password-protected in this baseline. DLNA queue is limited to 100 tracks; station list to 40. DLNA track metadata depends on decoder log format. Artwork is loaded by the browser. ICY metadata depends on the station. One custom EQ configuration is persisted; live coefficient changes may cause short transients. Spotify artwork is not implemented.

## Status
The original v0.7.1 firmware was reported working on the development hardware. The English-language repository preparation has not yet been target-built or hardware-tested. Source import and license review are pending. Keep this repository private until review is complete.
