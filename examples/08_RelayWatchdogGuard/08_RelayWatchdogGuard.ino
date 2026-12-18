#include <OceanRemote.h>

const uint8_t SAFE_RELAY_PIN = 4;
OceanRemoteNode node("relay-guard-01");
OceanRemoteTimer checkTimer(2000);

void setup() {
  Serial.begin(115200);
  pinMode(SAFE_RELAY_PIN, OUTPUT);
  digitalWrite(SAFE_RELAY_PIN, LOW);
  node.begin(Serial, "1.0.0");
}

void loop() {
  if (checkTimer.ready()) {
    float tempC = 6.2;
    bool on = tempC > 7.0;
    digitalWrite(SAFE_RELAY_PIN, on ? HIGH : LOW);
    node.clearMetrics();
    node.addMetric("temp_c", tempC, 1);
    node.addStatus("relay", on ? "on" : "off");
    node.publishSerial();
  }
}
