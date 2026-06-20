@echo off
setlocal

REM Author: HAMAILI Ahmed-Imad
REM Install the Arduino core and RadioHead library used by the LoRa sketch.

arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli lib install "RadioHead"
