#include "OceanRemote.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

OceanRemoteTimer::OceanRemoteTimer(unsigned long intervalMs)
    : _intervalMs(intervalMs), _lastTickMs(0), _firstRun(true) {}

void OceanRemoteTimer::setInterval(unsigned long intervalMs) { _intervalMs = intervalMs; }
unsigned long OceanRemoteTimer::interval() const { return _intervalMs; }

bool OceanRemoteTimer::ready() {
  unsigned long now = millis();
  if (_firstRun || (now - _lastTickMs >= _intervalMs)) {
    _firstRun = false;
    _lastTickMs = now;
    return true;
  }
  return false;
}

void OceanRemoteTimer::reset() {
  _lastTickMs = millis();
  _firstRun = false;
}

bool OceanRemotePinSafety::isEsp32FlashPin(uint8_t gpio) { return (gpio >= 6 && gpio <= 11); }
bool OceanRemotePinSafety::isEsp32InputOnlyPin(uint8_t gpio) { return (gpio >= 34 && gpio <= 39); }

bool OceanRemotePinSafety::isEsp32Adc2Pin(uint8_t gpio) {
  return (gpio == 0 || gpio == 2 || gpio == 4 || (gpio >= 12 && gpio <= 15) || (gpio >= 25 && gpio <= 27));
}

bool OceanRemotePinSafety::isSafeEsp32Pin(uint8_t gpio, bool wifiEnabled, bool needOutput) {
  if (isEsp32FlashPin(gpio)) return false;
  if (needOutput && isEsp32InputOnlyPin(gpio)) return false;
  if (wifiEnabled && gpio == 12) return false;
  return gpio <= 39;
}

bool OceanRemotePinSafety::isSafeEsp8266Pin(uint8_t gpio) {
  if (gpio >= 6 && gpio <= 11) return false;
  if (gpio == 0 || gpio == 2 || gpio == 15) return false;
  return (gpio <= 5 || (gpio >= 12 && gpio <= 14) || gpio == 16);
}

OceanRemoteNode::OceanRemoteNode(const char* deviceId)
    : _deviceId(deviceId), _firmwareTag("1.0.0"), _stream(nullptr), _metricCount(0), _seq(0) {}

void OceanRemoteNode::begin(Stream& serialPort, const char* firmwareTag) {
  _stream = &serialPort;
  if (firmwareTag != nullptr) _firmwareTag = firmwareTag;
  clearMetrics();
}

void OceanRemoteNode::setDeviceId(const char* deviceId) {
  if (deviceId != nullptr) _deviceId = deviceId;
}

void OceanRemoteNode::clearMetrics() { _metricCount = 0; }

bool OceanRemoteNode::addMetric(const char* key, float value, uint8_t decimals) {
  if (_metricCount >= OCEANREMOTE_MAX_METRICS || key == nullptr) return false;
  _metrics[_metricCount].key = key;
  _metrics[_metricCount].numValue = value;
  _metrics[_metricCount].strValue = nullptr;
  _metrics[_metricCount].decimals = decimals > 4 ? 4 : decimals;
  _metrics[_metricCount].isString = false;
  _metricCount++;
  return true;
}

bool OceanRemoteNode::addStatus(const char* key, const char* value) {
  if (_metricCount >= OCEANREMOTE_MAX_METRICS || key == nullptr || value == nullptr) return false;
  _metrics[_metricCount].key = key;
  _metrics[_metricCount].numValue = 0.0f;
  _metrics[_metricCount].strValue = value;
  _metrics[_metricCount].decimals = 0;
  _metrics[_metricCount].isString = true;
  _metricCount++;
  return true;
}

size_t OceanRemoteNode::buildJson(char* buffer, size_t bufferSize) const {
  if (buffer == nullptr || bufferSize < 32) return 0;
  int written = snprintf(
      buffer, bufferSize,
      "{\"id\":\"%s\",\"fw\":\"%s\",\"uptime_s\":%lu,\"metrics\":{",
      _deviceId ? _deviceId : "node",
      _firmwareTag ? _firmwareTag : "1.0.0",
      (unsigned long)(millis() / 1000UL));
  if (written < 0 || (size_t)written >= bufferSize) {
    buffer[bufferSize - 1] = '\0';
    return strlen(buffer);
  }
  size_t pos = (size_t)written;

  for (uint8_t i = 0; i < _metricCount; i++) {
    char valBuf[24];
    if (_metrics[i].isString) {
      snprintf(valBuf, sizeof(valBuf), "\"%s\"", _metrics[i].strValue);
    } else {
      dtostrf(_metrics[i].numValue, 0, _metrics[i].decimals, valBuf);
    }
    written = snprintf(buffer + pos, bufferSize - pos, "%s\"%s\":%s", (i == 0 ? "" : ","), _metrics[i].key, valBuf);
    if (written < 0 || pos + (size_t)written >= bufferSize - 3) break;
    pos += (size_t)written;
  }

  snprintf(buffer + pos, bufferSize - pos, "}}");
  return strlen(buffer);
}

size_t OceanRemoteNode::publishSerial() {
  char payload[256];
  size_t len = buildJson(payload, sizeof(payload));
  _seq++;
  if (_stream != nullptr && len > 0) _stream->println(payload);
  return len;
}

bool OceanRemoteNode::inRange(float value, float minAllowed, float maxAllowed) {
  return (value >= minAllowed && value <= maxAllowed);
}
