# Author: HAMAILI Ahmed-Imad
# Helper commands for Arduino CLI users.

FQBN ?= arduino:avr:mega
PORT ?= COM3
SKETCH = firmware/lora_positioning_signal_node

.PHONY: install compile-sender compile-receiver upload-sender upload-receiver parse-sample

install:
	arduino-cli core update-index
	arduino-cli core install arduino:avr
	arduino-cli lib install "RadioHead"

compile-sender:
	arduino-cli compile --fqbn $(FQBN) --build-property build.extra_flags="-DNODE_ROLE=ROLE_SENDER" $(SKETCH)

compile-receiver:
	arduino-cli compile --fqbn $(FQBN) --build-property build.extra_flags="-DNODE_ROLE=ROLE_RECEIVER" $(SKETCH)

upload-sender:
	arduino-cli upload -p $(PORT) --fqbn $(FQBN) --build-property build.extra_flags="-DNODE_ROLE=ROLE_SENDER" $(SKETCH)

upload-receiver:
	arduino-cli upload -p $(PORT) --fqbn $(FQBN) --build-property build.extra_flags="-DNODE_ROLE=ROLE_RECEIVER" $(SKETCH)

parse-sample:
	python tools/parse_serial_log.py results/sample_receiver_log.txt results/sample_receiver_log.csv
