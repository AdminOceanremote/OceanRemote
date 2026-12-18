#include <OceanRemote.h>

const uint8_t RELAY_PIN = 26;
const uint8_t ANALOG_PIN = 34;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("OceanRemote ESP32 Safe GPIO Pre-Flight Check");
  Serial.print("Relay GPIO26 safe with Wi-Fi + Output? ");
  Serial.println(OceanRemotePinSafety::isSafeEsp32Pin(RELAY_PIN, true, true) ? "YES" : "NO");
  Serial.print("Sensor GPIO34 ADC2 conflict with Wi-Fi? ");
  Serial.println(OceanRemotePinSafety::isEsp32Adc2Pin(ANALOG_PIN) ? "CONFLICT" : "SAFE (ADC1)");
}

void loop() {}
