#include <OceanRemote.h>

OceanRemoteNode node("multi-timer-01");
OceanRemoteTimer fastTimer(1000);
OceanRemoteTimer slowTimer(10000);
float latestAdc = 0.0f;

void setup() {
  Serial.begin(115200);
  node.begin(Serial, "1.0.0");
}

void loop() {
  if (fastTimer.ready()) latestAdc = (float)analogRead(A0);
  if (slowTimer.ready()) {
    node.clearMetrics();
    node.addMetric("adc_raw", latestAdc, 0);
    node.publishSerial();
  }
}
