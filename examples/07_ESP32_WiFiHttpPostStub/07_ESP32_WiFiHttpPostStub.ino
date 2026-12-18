#include <OceanRemote.h>
#if defined(ESP32)
#include <WiFi.h>
#endif

OceanRemoteNode node("esp32-gateway-01");
OceanRemoteTimer pushTimer(15000);

void setup() {
  Serial.begin(115200);
  node.begin(Serial, "1.0.0");
}

void loop() {
  if (pushTimer.ready()) {
    char payload[256];
    node.clearMetrics();
    node.addMetric("rssi_dbm", -62, 0);
    node.addStatus("link", "wifi");
    node.buildJson(payload, sizeof(payload));
    Serial.println(payload);
  }
}
