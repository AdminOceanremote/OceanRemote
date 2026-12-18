#include <OceanRemote.h>

OceanRemoteNode fridgeNode("cold-room-01");
OceanRemoteTimer sampleTimer(3000);

void setup() {
  Serial.begin(115200);
  fridgeNode.begin(Serial, "1.0.0");
}

void loop() {
  if (sampleTimer.ready()) {
    float probeTempC = 4.6;
    bool ok = OceanRemoteNode::inRange(probeTempC, 2.0, 8.0);
    fridgeNode.clearMetrics();
    fridgeNode.addMetric("temp_c", probeTempC, 2);
    fridgeNode.addStatus("alarm", ok ? "normal" : "excursion");
    fridgeNode.publishSerial();
  }
}
