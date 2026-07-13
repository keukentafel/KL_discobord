#pragma once
#include <Arduino.h>

// Drukknop met debounce + edge-detectie + lang-indrukken.
class Button {
public:
    void begin(uint8_t pin) {
        _pin = pin;
        pinMode(pin, INPUT_PULLUP);
        _state = _last = true;   // true = niet ingedrukt (pullup)
    }

    void update() {
        bool raw = digitalRead(_pin);
        uint32_t now = millis();
        if (raw != _last) { _last = raw; _tChange = now; }
        if (now - _tChange > DEBOUNCE && raw != _state) {
            _state = raw;
            if (!_state) { _pressedEdge = true;  _tPress = now; }  // net ingedrukt
            else         { _releasedEdge = true; }                 // net losgelaten
        }
    }

    bool pressed()  { bool e = _pressedEdge;  _pressedEdge  = false; return e; }
    bool released() { bool e = _releasedEdge; _releasedEdge = false; return e; }
    bool isDown()   { return !_state; }
    uint32_t heldMs() { return isDown() ? (millis() - _tPress) : 0; }
    void clearEdges() { _pressedEdge = _releasedEdge = false; }

private:
    static const uint16_t DEBOUNCE = 20;
    uint8_t  _pin = 0;
    bool     _state = true, _last = true;
    bool     _pressedEdge = false, _releasedEdge = false;
    uint32_t _tChange = 0, _tPress = 0;
};

// Aan/uit schakelaar.
class Switch {
public:
    void begin(uint8_t pin) { _pin = pin; pinMode(pin, INPUT_PULLUP); }
    bool on() { return digitalRead(_pin) == LOW; }  // aan = doorverbonden met GND
private:
    uint8_t _pin = 0;
};
