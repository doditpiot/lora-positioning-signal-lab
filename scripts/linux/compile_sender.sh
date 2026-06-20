#!/usr/bin/env bash
set -euo pipefail

# Author: HAMAILI Ahmed-Imad
# Compile the sketch in sender mode for Arduino Mega.

cd "$(dirname "$0")/../.."
arduino-cli compile --fqbn arduino:avr:mega --build-property build.extra_flags="-DNODE_ROLE=ROLE_SENDER" firmware/lora_positioning_signal_node
