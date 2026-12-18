#include <OceanRemote.h>

OceanRemoteNode unoNode("uno-logger-01");
OceanRemoteTimer logTimer(2500);

void setup() {
  Serial.begin(115200);
  unoNode.begin(Serial, "1.0.0");
}

void loop() {
  if (logTimer.ready()) {
    float volts = (analogRead(A0) * 5.0f) / 1023.0f;
    unoNode.clearMetrics();
    unoNode.addMetric("a0_v", volts, 2);
    unoNode.publishSerial();
  }
}
