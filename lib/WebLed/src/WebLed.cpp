#include "WebLed.h"

#include <LittleFS.h>
#include <string.h>

namespace {

const char* mimeType(const String& path) {
  if (path.endsWith(".html") || path.endsWith(".htm")) return "text/html; charset=utf-8";
  if (path.endsWith(".css")) return "text/css; charset=utf-8";
  if (path.endsWith(".js")) return "application/javascript; charset=utf-8";
  if (path.endsWith(".json")) return "application/json; charset=utf-8";
  if (path.endsWith(".svg")) return "image/svg+xml";
  if (path.endsWith(".png")) return "image/png";
  if (path.endsWith(".jpg") || path.endsWith(".jpeg")) return "image/jpeg";
  if (path.endsWith(".ico")) return "image/x-icon";
  return "text/plain; charset=utf-8";
}

String jsonEscape(const String& value) {
  String out;
  out.reserve(value.length() + 8);
  for (unsigned int i = 0; i < value.length(); ++i) {
    char c = value[i];
    if (c == '\\' || c == '"') out += '\\';
    out += c;
  }
  return out;
}

}

WebLed::WebLed(const Config& config) : _server(config.port), _count(0) {
  strncpy(_apSsid, config.apSsid ? config.apSsid : "VATSU-LED", sizeof(_apSsid) - 1);
  _apSsid[sizeof(_apSsid) - 1] = '\0';
  strncpy(_apPassword, config.apPassword ? config.apPassword : "123456789", sizeof(_apPassword) - 1);
  _apPassword[sizeof(_apPassword) - 1] = '\0';
}

bool WebLed::addLed(const char* name, uint8_t pin, bool inverted) {
  if (_count >= kMaxLeds || name == nullptr) return false;
  return addLed(name, new Led(pin, inverted));
}

bool WebLed::addLed(const char* name, Led* led) {
  if (_count >= kMaxLeds || name == nullptr || led == nullptr) return false;
  _names[_count] = name;
  _leds[_count] = led;
  ++_count;
  return true;
}

void WebLed::begin() {
  if (!LittleFS.begin()) {
    LittleFS.format();
    LittleFS.begin();
  }

  for (uint8_t i = 0; i < _count; ++i) _leds[i]->begin();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(_apSsid, _apPassword);

  _server.on("/api/leds", HTTP_GET, [this]() { handleList(); });
  for (uint8_t i = 0; i < _count; ++i) {
    String base = "/api/led/" + String(i);
    _server.on(base + "/on", HTTP_GET, [this, i]() { handleAction(i, 1); });
    _server.on(base + "/off", HTTP_GET, [this, i]() { handleAction(i, 0); });
    _server.on(base + "/toggle", HTTP_GET, [this, i]() { handleAction(i, 2); });
  }
  _server.onNotFound([this]() { handleFile(_server.uri()); });

  _server.begin();
}

String WebLed::ledJson(uint8_t index) const {
  String json = "{";
  json += "\"index\":" + String(index);
  json += ",\"name\":\"" + jsonEscape(_names[index]) + "\"";
  json += ",\"pin\":" + String(_leds[index]->pin());
  json += ",\"state\":" + String(_leds[index]->state() ? "true" : "false");
  json += "}";
  return json;
}

void WebLed::handleList() {
  String json = "[";
  for (uint8_t i = 0; i < _count; ++i) {
    if (i) json += ',';
    json += ledJson(i);
  }
  json += ']';
  _server.send(200, "application/json; charset=utf-8", json);
}

void WebLed::handleAction(uint8_t index, uint8_t action) {
  if (index >= _count) {
    _server.send(404, "application/json; charset=utf-8", "{\"error\":\"unknown led\"}");
    return;
  }
  if (action == 1) _leds[index]->on();
  else if (action == 0) _leds[index]->off();
  else _leds[index]->toggle();
  handleState(index);
}

void WebLed::handleState(uint8_t index) {
  if (index >= _count) {
    _server.send(404, "application/json; charset=utf-8", "{\"error\":\"unknown led\"}");
    return;
  }
  _server.send(200, "application/json; charset=utf-8", ledJson(index));
}

void WebLed::handleFile(const String& path) {
  if (path.indexOf("..") >= 0) {
    _server.send(403, "text/plain; charset=utf-8", "403 Forbidden");
    return;
  }
  String filePath = path;
  if (filePath.length() == 0 || filePath == "/") filePath = "/index.html";
  if (!LittleFS.exists(filePath)) {
    _server.send(404, "text/plain; charset=utf-8", "404 Not Found");
    return;
  }
  File file = LittleFS.open(filePath, "r");
  if (!file) {
    _server.send(500, "text/plain; charset=utf-8", "500 Internal Error");
    return;
  }
  _server.streamFile(file, mimeType(filePath));
  file.close();
}
