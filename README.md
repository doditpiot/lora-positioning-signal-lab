# LoRa Positioning Signal Lab

**Author:** HAMAILI Ahmed-Imad

This project contains an Arduino LoRa signal experiment built around the RFM95 radio module and the RadioHead `RH_RF95` library. The board can be flashed either as a sender or as a receiver. The sender transmits numbered LoRa packets, while the receiver logs the payload and RSSI values through the Serial Monitor.

The goal is to keep a clean base for positioning-system experiments: send repeatable radio packets, collect received signal strength, and keep the measurements easy to parse later.

![LoRa lab architecture](docs/figures/lora-lab-architecture.png)

## What the project does

The firmware supports two roles:

- **Sender**: sends a packet every two seconds.
- **Receiver**: listens for packets and prints the received payload with RSSI.

A transmitted packet looks like this:

```txt
node=LO53-A;seq=4;time_ms=8012;label=LO53 Practice
```

A receiver log line looks like this:

```txt
[RX] payload="node=LO53-A;seq=4;time_ms=8012;label=LO53 Practice" bytes=52 rssi=-47 dBm
```

The RSSI value can then be used for simple radio coverage analysis or for later positioning experiments based on signal strength.

## Hardware used

The code is written for an Arduino board connected to an RFM95 LoRa module.

Default pin mapping:

| RFM95 signal | Arduino pin |
|---|---:|
| CS | 8 |
| RST | 4 |
| INT | 3 |
| SPI MOSI | hardware SPI |
| SPI MISO | hardware SPI |
| SPI SCK | hardware SPI |

Default radio settings:

| Parameter | Value |
|---|---:|
| Frequency | 868.1 MHz |
| TX power | 13 dBm |
| Bandwidth | 125 kHz |
| Coding rate | 4/5 |
| Send interval | 2000 ms |
| Serial baudrate | 115200 |

Check the legal LoRa frequency band for your country before transmitting.

## Repository structure

```txt
firmware/
  lora_positioning_signal_node/
    lora_positioning_signal_node.ino
    Config.h

legacy/
  ReceivingALoraSignal_original.ino

docs/
  figures/
  screenshots/
  notes/

results/
  sample_receiver_log.txt
  sample_receiver_log.csv

tools/
  parse_serial_log.py

scripts/
  windows/
  linux/
```

The original sketch is kept in `legacy/` for reference. The maintained version is in `firmware/lora_positioning_signal_node/`.

## Communication flow

![Packet flow](docs/figures/packet-flow.png)

1. The sender builds a compact text packet.
2. The RFM95 module transmits the packet over LoRa.
3. The receiver checks whether a packet is available.
4. The receiver prints the payload, packet size and RSSI to the Serial Monitor.
5. The log can be parsed into CSV for later analysis.

## Arduino setup

Install Arduino CLI if you want to use the included scripts.

Then install the required core and library:

### Windows

```bat
scripts\windows\install_dependencies.bat
```

### Linux

```bash
scripts/linux/install_dependencies.sh
```

The project uses:

- `arduino:avr`
- `RadioHead`

If you prefer Arduino IDE, install the **RadioHead** library from the Library Manager, open the sketch folder and upload normally.

## Compile the sender

### Windows

```bat
scripts\windows\compile_sender.bat
```

### Linux

```bash
scripts/linux/compile_sender.sh
```

## Compile the receiver

### Windows

```bat
scripts\windows\compile_receiver.bat
```

### Linux

```bash
scripts/linux/compile_receiver.sh
```

## Upload to a board

Replace the serial port with your board port.

### Sender on Windows

```bat
scripts\windows\upload_sender.bat COM3
```

### Receiver on Windows

```bat
scripts\windows\upload_receiver.bat COM4
```

### Sender on Linux

```bash
scripts/linux/upload_sender.sh /dev/ttyACM0
```

### Receiver on Linux

```bash
scripts/linux/upload_receiver.sh /dev/ttyACM1
```

## Change the board role manually

The role can also be changed in `Config.h`:

```cpp
#define NODE_ROLE ROLE_SENDER
```

or:

```cpp
#define NODE_ROLE ROLE_RECEIVER
```

Use sender mode for the transmitting board and receiver mode for the listening board.

## Parse receiver logs

Copy receiver Serial Monitor lines into a text file, then run:

### Windows

```bat
python tools\parse_serial_log.py results\sample_receiver_log.txt results\sample_receiver_log.csv
```

### Linux

```bash
python3 tools/parse_serial_log.py results/sample_receiver_log.txt results/sample_receiver_log.csv
```

Example output:

```csv
node,seq,sender_time_ms,label,bytes,rssi_dbm
LO53-A,0,2010,LO53 Practice,51,-42
LO53-A,1,4012,LO53 Practice,51,-43
LO53-A,2,6014,LO53 Practice,51,-45
LO53-A,3,8016,LO53 Practice,51,-46
```

![Sample RSSI log](docs/figures/sample-rssi-log.png)

## Screenshots

The screenshots below show the original Arduino IDE workflow and Serial Monitor tests.

| Arduino IDE | Serial Monitor |
|---|---|
| ![Arduino build and upload](docs/screenshots/arduino-ide-build-and-upload.png) | ![Serial monitor LoRa packets](docs/screenshots/arduino-ide-serial-monitor-lora-packets.png) |

More screenshots are available in `docs/screenshots/`.

## Notes on positioning

RSSI can help compare radio signal strength between known positions, but it is not a precise distance measurement. Walls, reflections, antenna orientation and interference can all change the value.

For a positioning experiment, the clean workflow is:

1. Keep the receiver fixed.
2. Place the sender at a known location.
3. Record several packets and RSSI values.
4. Save the receiver log.
5. Repeat for multiple positions.
6. Compare the RSSI distribution between positions.

Detailed notes are in:

```txt
docs/notes/lora-positioning-notes.md
```

## GitHub description

```txt
Arduino LoRa signal experiment for positioning-system practice, with sender/receiver firmware, RSSI logging, serial-log parsing and documented radio settings.
```
