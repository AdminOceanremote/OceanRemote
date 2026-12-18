#include <OceanRemote.h>

const uint8_t PINS[] = {0, 2, 4, 5, 12, 13, 14, 15};

void setup() {
  Serial.begin(115200);
  delay(500);
  for (uint8_t i = 0; i < sizeof(PINS); i++) {
    Serial.print("ESP8266 GPIO");
    Serial.print(PINS[i]);
    Serial.print(": ");
    Serial.println(OceanRemotePinSafety::isSafeEsp8266Pin(PINS[i]) ? "SAFE" : "BOOT-STRAP / AVOID");
  }
}

void loop() {}
