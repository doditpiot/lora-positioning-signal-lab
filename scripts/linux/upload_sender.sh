#!/usr/bin/env bash
set -euo pipefail

# Author: HAMAILI Ahmed-Imad
# Usage: ./scripts/linux/upload_sender.sh /dev/ttyACM0

if [ $# -ne 1 ]; then
  echo "Usage: scripts/linux/upload_sender.sh SERIAL_PORT"
  echo "Example: scripts/linux/upload_sender.sh /dev/ttyACM0"
  exit 1
fi

cd "$(dirname "$0")/../.."
arduino-cli upload -p "$1" --fqbn arduino:avr:mega --build-property build.extra_flags="-DNODE_ROLE=ROLE_SENDER" firmware/lora_positioning_signal_node
