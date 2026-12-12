# ESP32 Audio Hub

ESPHome-based network audio player for ESP32-S3 with a PCM5102A DAC. Version 0.7.1 has been built successfully with ESPHome 2026.11.1 in GitHub Actions, and the English-language version has been tested on the original ESP32-S3 / PCM5102A hardware.

## Features

- Sendspin / Music Assistant, including Spotify via Music Assistant (not standalone Spotify Connect).
- HTTP/HTTPS web radio, up to 40 editable stations, ICY metadata when available.
- DLNA browser and renderer, automatic track advancement, queue and artwork.
- 10-band stereo EQ, preamp, balance, bass boost, presets and persistent L/R channel swap.
- Browser-based control on port 8192; ESPHome diagnostics on port 80.

## Screenshots

### Web radio and station management

![Web radio playback with ICY metadata and station logo](docs/screenshots/web-radio.png)

![Editable radio station list](docs/screenshots/radio-stations.png)

### 10-band stereo DSP equalizer

![Equalizer, preamp, balance, channel swap and DSP diagnostics](docs/screenshots/equalizer.png)

### DLNA library and playback

![DLNA server discovery](docs/screenshots/dlna-discovery.png)

![Browse a DLNA music library by artist](docs/screenshots/dlna-browser.png)

![DLNA playback with track metadata and album artwork](docs/screenshots/dlna-playback.png)

Screenshots are from a real device running v0.7.1. Third-party station logos, album artwork and trademarks shown in the interface belong to their respective owners; they are not licensed under the project's GPL license.

## Hardware

ESP32-S3 with 16 MB flash and 8 MB octal PSRAM; PCM5102A I2S DAC. Tested configuration uses GPIO21 (BCK), GPIO47 (LRCK), GPIO38 (DIN), common ground. Verify your DAC module's power, mute and SCK requirements before wiring. No display or RTC is required.

## Installation

Use ESPHome 2026.11.1 with ESP-IDF. The DSP linker hook is version-specific. Copy `esp32-streamer.yaml` and the complete `components/` directory into your ESPHome configuration directory. Merge the keys from `secrets.example.yaml` into your own `secrets.yaml` (use a unique fallback AP password). Do not commit `secrets.yaml`. Validate, build and install via ESPHome. Open `http://DEVICE_IP:8192/` on the local network.

The original node name is retained for compatibility with existing installations; for a new installation choose a unique ESPHome node name. Fallback AP configuration is available when the configured Wi-Fi network is unavailable. Connect to ESP32 Streamer Setup and open `http://192.168.4.1/` using your chosen password.

## EQ

Initially bypassed unless saved settings exist. Enable EQ, choose a preset or adjust sliders, and use Save to persist settings. For boosts, reduce preamp to prevent clipping. Swap L/R works independently of EQ; Save persists it. DSP check counts total / EQ-enabled PCM blocks since boot (swap-only blocks are not counted as EQ-enabled). One custom configuration is saved. The bass boost is a +6 dB peaking filter at 80 Hz. Coefficient changes may cause short transients.

## Security and limitations

The web interfaces, OTA configuration and DLNA control in this baseline are unauthenticated. Do not expose them to the Internet or untrusted clients; use a trusted or isolated LAN. DLNA browsing accepts private IPv4 HTTP servers, the queue is limited to 100 tracks and metadata depends on the decoder log format. Artwork is loaded in the browser; Spotify artwork is not implemented. Radio metadata depends on the station; redirects are not supported by the ICY metadata fetcher. Station records with logos are not backward compatible with earlier firmware; back up the station list. The original source includes no bundled third-party libraries; ESPHome and ESP-IDF are build dependencies. See `THIRD_PARTY_NOTICES.md`.

## Status

The first GitHub Actions build succeeded (commit `06f1beb`, ESPHome 2026.11.1). The English-language firmware has also been tested by the project owner on the original hardware, including web radio, DLNA and DSP controls. This does not constitute a complete hardware compatibility or regression test. Final third-party dependency and source provenance review is pending. No firmware binaries are distributed.

## License

Project source: GNU General Public License version 3 (see [LICENSE](LICENSE)). Third-party dependencies and displayed media remain subject to their own terms; see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
