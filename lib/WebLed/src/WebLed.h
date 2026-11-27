#ifndef WEBLED_H
#define WEBLED_H

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "Led.h"

class WebLed {
 public:
  struct Config {
    const char* apSsid;
    const char* apPassword;
    uint16_t port;

    Config(const char* ssid = "VATSU-LED", const char* password = "123456789", uint16_t serverPort = 80)
        : apSsid(ssid), apPassword(password), port(serverPort) {}
  };

  explicit WebLed(const Config& config = Config());

  bool addLed(const char* name, uint8_t pin, bool inverted = false);
  bool addLed(const char* name, Led* led);

  void begin();
  void handle() { _server.handleClient(); }

  uint8_t count() const { return _count; }
  String ip() const { return WiFi.softAPIP().toString(); }

 private:
  enum { kMaxLeds = 12 };

  void handleList();
  void handleAction(uint8_t index, uint8_t action);
  void handleState(uint8_t index);
  void handleFile(const String& path);
  String ledJson(uint8_t index) const;

  ESP8266WebServer _server;
  const char* _names[kMaxLeds];
  Led* _leds[kMaxLeds];
  uint8_t _count;
  char _apSsid[32];
  char _apPassword[32];
};

#endif
