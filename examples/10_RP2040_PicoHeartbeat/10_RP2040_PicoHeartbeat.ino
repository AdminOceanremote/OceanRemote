#include <OceanRemote.h>

OceanRemoteNode picoNode("pico-node-01");
OceanRemoteTimer heartbeat(4000);

void setup() {
  Serial.begin(115200);
  picoNode.begin(Serial, "1.0.0");
}

void loop() {
  if (heartbeat.ready()) {
    picoNode.clearMetrics();
    picoNode.addStatus("mcu", "rp2040");
    picoNode.publishSerial();
  }
}
