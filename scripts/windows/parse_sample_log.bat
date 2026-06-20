@echo off
setlocal

REM Author: HAMAILI Ahmed-Imad
REM Parse the included sample Serial Monitor log into CSV.

cd /d "%~dp0\..\.."
python tools\parse_serial_log.py results\sample_receiver_log.txt results\sample_receiver_log.csv
