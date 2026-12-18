#include <OceanRemote.h>

OceanRemoteNode node("json-buf-01");
OceanRemoteTimer timer(5000);

void setup() {
  Serial.begin(115200);
  node.begin(Serial, "1.0.0");
}

void loop() {
  if (timer.ready()) {
    char json[256];
    node.clearMetrics();
    node.addMetric("voltage_v", 3.31, 2);
    node.addStatus("power", "battery");
    node.buildJson(json, sizeof(json));
    Serial.println(json);
  }
}
