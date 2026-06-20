#!/usr/bin/env bash
set -euo pipefail

# Author: HAMAILI Ahmed-Imad
# Usage: ./scripts/linux/upload_receiver.sh /dev/ttyACM1

if [ $# -ne 1 ]; then
  echo "Usage: scripts/linux/upload_receiver.sh SERIAL_PORT"
  echo "Example: scripts/linux/upload_receiver.sh /dev/ttyACM1"
  exit 1
fi

cd "$(dirname "$0")/../.."
arduino-cli upload -p "$1" --fqbn arduino:avr:mega --build-property build.extra_flags="-DNODE_ROLE=ROLE_RECEIVER" firmware/lora_positioning_signal_node
