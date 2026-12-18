#ifndef OCEANREMOTE_H
#define OCEANREMOTE_H

#include <Arduino.h>

#define OCEANREMOTE_VERSION "1.0.0"
#define OCEANREMOTE_MAX_METRICS 8

class OceanRemoteTimer {
public:
  explicit OceanRemoteTimer(unsigned long intervalMs = 5000UL);
  void setInterval(unsigned long intervalMs);
  unsigned long interval() const;
  bool ready();
  void reset();

private:
  unsigned long _intervalMs;
  unsigned long _lastTickMs;
  bool _firstRun;
};

class OceanRemotePinSafety {
public:
  static bool isEsp32FlashPin(uint8_t gpio);
  static bool isEsp32InputOnlyPin(uint8_t gpio);
  static bool isEsp32Adc2Pin(uint8_t gpio);
  static bool isSafeEsp32Pin(uint8_t gpio, bool wifiEnabled = true, bool needOutput = false);
  static bool isSafeEsp8266Pin(uint8_t gpio);
};

class OceanRemoteNode {
public:
  explicit OceanRemoteNode(const char* deviceId = "node-01");
  void begin(Stream& serialPort, const char* firmwareTag = "1.0.0");
  void setDeviceId(const char* deviceId);
  void clearMetrics();
  bool addMetric(const char* key, float value, uint8_t decimals = 2);
  bool addStatus(const char* key, const char* value);
  size_t buildJson(char* buffer, size_t bufferSize) const;
  size_t publishSerial();
  static bool inRange(float value, float minAllowed, float maxAllowed);

private:
  struct MetricItem {
    const char* key;
    float numValue;
    const char* strValue;
    uint8_t decimals;
    bool isString;
  };

  const char* _deviceId;
  const char* _firmwareTag;
  Stream* _stream;
  MetricItem _metrics[OCEANREMOTE_MAX_METRICS];
  uint8_t _metricCount;
  uint32_t _seq;
};

#endif
