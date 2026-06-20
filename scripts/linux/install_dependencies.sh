#!/usr/bin/env bash
set -euo pipefail

# Author: HAMAILI Ahmed-Imad
# Install the Arduino core and RadioHead library used by the LoRa sketch.

arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli lib install "RadioHead"
