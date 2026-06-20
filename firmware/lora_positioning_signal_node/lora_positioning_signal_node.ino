/*
 * LoRa Positioning Signal Lab
 * Author: HAMAILI Ahmed-Imad
 *
 * This sketch can run as either a LoRa sender or a LoRa receiver.
 *
 * Sender mode:
 *   - Builds a small numbered packet.
 *   - Sends it over LoRa every SEND_INTERVAL_MS milliseconds.
 *   - Prints the transmitted packet to the Serial Monitor.
 *
 * Receiver mode:
 *   - Waits for LoRa packets.
 *   - Prints the received payload, packet size and RSSI value.
 *   - The RSSI value can be reused later for simple signal-strength analysis
 *     or positioning experiments based on radio coverage.
 *
 * Required Arduino libraries:
 *   - SPI
 *   - RadioHead RH_RF95
 */

#include <SPI.h>
#include <RH_RF95.h>
#include "Config.h"

RH_RF95 radio(RFM95_CS, RFM95_INT);

static unsigned long packetCounter = 0;
static unsigned long lastSendTime = 0;

void resetRadioModule() {
  pinMode(RFM95_RST, OUTPUT);
  digitalWrite(RFM95_RST, HIGH);
  delay(10);
  digitalWrite(RFM95_RST, LOW);
  delay(10);
  digitalWrite(RFM95_RST, HIGH);
  delay(10);
}

void configureRadio() {
  resetRadioModule();

  if (!radio.init()) {
    Serial.println("[ERROR] LoRa initialization failed. Check wiring and module power.");
    while (true) {
      delay(1000);
    }
  }

  if (!radio.setFrequency(LORA_FREQUENCY_MHZ)) {
    Serial.println("[ERROR] Could not set LoRa frequency.");
    while (true) {
      delay(1000);
    }
  }

  // Original lab modem profile: 125 kHz bandwidth, coding rate 4/5.
  // RH_RF95::Bw125Cr45Sf128 corresponds to a short-range, responsive lab profile.
  radio.setModemConfig(RH_RF95::Bw125Cr45Sf128);
  radio.setTxPower(LORA_TX_POWER_DBM, false);
}

void printStartupBanner() {
  Serial.println();
  Serial.println("====================================");
  Serial.println("LoRa Positioning Signal Lab");
  Serial.println("Author: HAMAILI Ahmed-Imad");
  Serial.print("Role: ");
#if NODE_ROLE == ROLE_SENDER
  Serial.println("sender");
#else
  Serial.println("receiver");
#endif
  Serial.print("Frequency: ");
  Serial.print(LORA_FREQUENCY_MHZ, 1);
  Serial.println(" MHz");
  Serial.print("TX power: ");
  Serial.print(LORA_TX_POWER_DBM);
  Serial.println(" dBm");
  Serial.println("====================================");
}

void sendPositioningPacket() {
  char packet[MAX_PACKET_SIZE];
  unsigned long now = millis();

  int written = snprintf(
    packet,
    sizeof(packet),
    "node=%s;seq=%lu;time_ms=%lu;label=%s",
    NODE_ID,
    packetCounter,
    now,
    MESSAGE_PREFIX
  );

  if (written <= 0 || written >= (int)sizeof(packet)) {
    Serial.println("[ERROR] Packet formatting failed or packet is too long.");
    return;
  }

  radio.send((uint8_t *)packet, strlen(packet));
  radio.waitPacketSent();

  Serial.print("[TX] ");
  Serial.println(packet);

  packetCounter++;
}

void receivePositioningPacket() {
  if (!radio.available()) {
    return;
  }

  uint8_t buffer[MAX_PACKET_SIZE];
  uint8_t length = sizeof(buffer);

  if (!radio.recv(buffer, &length)) {
    Serial.println("[WARN] Packet reception failed.");
    return;
  }

  if (length >= sizeof(buffer)) {
    length = sizeof(buffer) - 1;
  }

  buffer[length] = '\0';

  Serial.print("[RX] payload=\"");
  Serial.print((char *)buffer);
  Serial.print("\" bytes=");
  Serial.print(length);
  Serial.print(" rssi=");
  Serial.print(radio.lastRssi());
  Serial.println(" dBm");
}

void setup() {
  Serial.begin(SERIAL_BAUDRATE);
  while (!Serial) {
    ;
  }

  configureRadio();
  printStartupBanner();
}

void loop() {
#if NODE_ROLE == ROLE_SENDER
  unsigned long now = millis();
  if (now - lastSendTime >= SEND_INTERVAL_MS) {
    lastSendTime = now;
    sendPositioningPacket();
  }
#else
  receivePositioningPacket();
#endif
}
