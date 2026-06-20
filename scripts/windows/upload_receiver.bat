@echo off
setlocal

REM Author: HAMAILI Ahmed-Imad
REM Usage: upload_receiver.bat COM4

if "%~1"=="" (
  echo Usage: scripts\windows\upload_receiver.bat COM_PORT
  echo Example: scripts\windows\upload_receiver.bat COM4
  exit /b 1
)

cd /d "%~dp0\..\.."
arduino-cli upload -p %1 --fqbn arduino:avr:mega --build-property build.extra_flags="-DNODE_ROLE=ROLE_RECEIVER" firmware\lora_positioning_signal_node
