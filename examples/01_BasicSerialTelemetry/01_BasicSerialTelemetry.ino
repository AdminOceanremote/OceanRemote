#include <OceanRemote.h>

OceanRemoteNode node("bench-node-01");
OceanRemoteTimer reportTimer(5000);

void setup() {
  Serial.begin(115200);
  node.begin(Serial, "1.0.0");
}

void loop() {
  if (reportTimer.ready()) {
    node.clearMetrics();
    node.addMetric("temp_c", 23.45, 2);
    node.addMetric("humidity_pct", 48.2, 1);
    node.addStatus("state", "ok");
    node.publishSerial();
  }
}
