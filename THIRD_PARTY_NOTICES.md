# Third-party dependencies and licensing review

- ESPHome (target version 2026.11.1): https://github.com/esphome/esphome/blob/dev/LICENSE — upstream C/C++ runtime GPLv3; other code including Python MIT. This external component integrates directly with the runtime and wraps an I2S speaker method.
- ESP-IDF: https://github.com/espressif/esp-idf/blob/master/LICENSE — Apache-2.0 generally, with additional component-specific licenses.
- Music Assistant and Spotify are external services/software, not bundled by this repository. Spotify playback is through Music Assistant.

Recommended project license: GPL-3.0, subject to owner approval and source provenance review. This note does not grant a license. Before distributing firmware binaries, audit the exact pinned build dependencies, retain required notices and provide corresponding source as required. No compiled firmware is included in this candidate.
