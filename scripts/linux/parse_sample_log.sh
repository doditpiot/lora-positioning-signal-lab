#!/usr/bin/env bash
set -euo pipefail

# Author: HAMAILI Ahmed-Imad
# Parse the included sample Serial Monitor log into CSV.

cd "$(dirname "$0")/../.."
python3 tools/parse_serial_log.py results/sample_receiver_log.txt results/sample_receiver_log.csv
