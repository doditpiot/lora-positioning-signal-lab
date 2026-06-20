#ifndef LORA_POSITIONING_CONFIG_H
#define LORA_POSITIONING_CONFIG_H

/*
 * Author: HAMAILI Ahmed-Imad
 * Project: LoRa Positioning Signal Lab
 *
 * This configuration file keeps all hardware and radio parameters in one place.
 * Edit these values before flashing the Arduino board.
 */

// Select the role of this board.
// ROLE_SENDER periodically transmits numbered packets.
// ROLE_RECEIVER listens for packets and prints packet metadata to Serial.
#define ROLE_SENDER 1
#define ROLE_RECEIVER 2

#ifndef NODE_ROLE
#define NODE_ROLE ROLE_SENDER
#endif

// RadioHead RH_RF95 wiring for a common RFM95 LoRa shield/module.
#define RFM95_CS 8
#define RFM95_RST 4
#define RFM95_INT 3

// LoRa frequency used in the original lab setup.
// Check local radio regulations before changing or transmitting.
#define LORA_FREQUENCY_MHZ 868.1

// Transmission power in dBm.
// Keep it moderate during lab tests to avoid unnecessary interference.
#define LORA_TX_POWER_DBM 13

// Packet settings.
#define NODE_ID "LO53-A"
#define MESSAGE_PREFIX "LO53 Practice"
#define SEND_INTERVAL_MS 2000UL
#define SERIAL_BAUDRATE 115200
#define MAX_PACKET_SIZE 240

#endif
