#ifndef LED_H
#define LED_H

#include <Arduino.h>

class Led {
 public:
  Led(uint8_t pin, bool inverted = false) : _pin(pin), _inverted(inverted), _state(false) {}

  void begin() const {
    pinMode(_pin, OUTPUT);
    write(_state);
  }

  void set(bool state) {
    _state = state;
    write(_state);
  }

  void on() { set(true); }
  void off() { set(false); }
  void toggle() { set(!_state); }

  bool state() const { return _state; }
  uint8_t pin() const { return _pin; }

 private:
  void write(bool state) const {
    digitalWrite(_pin, (state != _inverted) ? HIGH : LOW);
  }

  uint8_t _pin;
  bool _inverted;
  bool _state;
};

#endif
