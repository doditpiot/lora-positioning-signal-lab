# LoRa positioning notes

**Author:** HAMAILI Ahmed-Imad

This project is not a full indoor positioning system by itself. It is the radio layer used to send and receive small LoRa packets. Once the receiver logs RSSI values for several known points, those measurements can be reused to study coverage, compare positions or build a simple fingerprinting table.

## Why RSSI matters

RSSI is the received signal strength indicator. In a controlled lab, it can give a rough idea of how strong the link is between the sender and the receiver.

In practice, RSSI is noisy. It changes with obstacles, antenna direction, walls, reflections and body shadowing. Because of that, the project logs RSSI as an experimental indicator, not as an exact distance measurement.

## Suggested measurement workflow

1. Flash one board as sender.
2. Flash another board as receiver.
3. Keep the receiver fixed.
4. Move the sender to a known position.
5. Copy the receiver Serial Monitor output.
6. Parse the log with `tools/parse_serial_log.py`.
7. Repeat the measurement for several positions.
8. Compare RSSI values between positions.

## Packet format

The sketch sends a compact text payload:

```txt
node=LO53-A;seq=12;time_ms=24011;label=LO53 Practice
```

Fields:

- `node`: sender identifier
- `seq`: packet sequence number
- `time_ms`: sender uptime in milliseconds
- `label`: lab label or experiment name

This format is easy to read in the Serial Monitor and easy to parse later.
