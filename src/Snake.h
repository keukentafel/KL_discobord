#pragma once
#include "Matrix.h"

// Snake met relatieve besturing (2 knoppen): draai links / draai rechts.
class Snake {
public:
    void reset() {
        _len  = 3;
        _dir  = 1;              // 0=op 1=rechts 2=neer 3=links
        _dead = false;
        _speed = 220;
        for (int i = 0; i < _len; i++) { _bx[i] = 3 - i; _by[i] = 5; }
        placeFood();
        _lastTick = millis();
    }

    void turnLeft()  { _dir = (_dir + 3) & 3; }
    void turnRight() { _dir = (_dir + 1) & 3; }

    void update() {
        if (_dead) { if (millis() - _deadAt > 1500) reset(); return; }
        if (millis() - _lastTick < _speed) return;
        _lastTick = millis();

        int8_t nx = _bx[0], ny = _by[0];
        switch (_dir) { case 0: ny--; break; case 1: nx++; break;
                        case 2: ny++; break; case 3: nx--; break; }

        // muur = game over
        if (nx < 0 || nx >= MATRIX_WIDTH || ny < 0 || ny >= MATRIX_HEIGHT) { die(); return; }
        // zichzelf raken = game over
        for (int i = 0; i < _len; i++) if (_bx[i] == nx && _by[i] == ny) { die(); return; }

        for (int i = _len; i > 0; i--) { _bx[i] = _bx[i - 1]; _by[i] = _by[i - 1]; }
        _bx[0] = nx; _by[0] = ny;

        if (nx == _fx && ny == _fy) {                 // appel gegeten
            if (_len < NUM_LEDS - 1) _len++;
            if (_speed > 90) _speed -= 4;             // iets sneller
            placeFood();
        }
    }

    void draw() {
        clearAll();
        if (_dead) {                                  // knipper rood bij game over
            if ((millis() / 250) & 1)
                for (int i = 0; i < _len; i++) setPixel(_bx[i], _by[i], CRGB::Red);
            return;
        }
        setPixel(_fx, _fy, CRGB::Red);                // appel
        for (int i = 0; i < _len; i++)
            setPixel(_bx[i], _by[i], i == 0 ? CRGB(0, 255, 0) : CRGB(0, 120, 0));
    }

private:
    void die() { _dead = true; _deadAt = millis(); }

    void placeFood() {
        for (int t = 0; t < 200; t++) {
            int8_t x = random8(MATRIX_WIDTH), y = random8(MATRIX_HEIGHT);
            bool onSnake = false;
            for (int i = 0; i < _len; i++) if (_bx[i] == x && _by[i] == y) { onSnake = true; break; }
            if (!onSnake) { _fx = x; _fy = y; return; }
        }
    }

    int8_t   _bx[NUM_LEDS], _by[NUM_LEDS];
    int      _len = 3;
    uint8_t  _dir = 1;
    int8_t   _fx = 0, _fy = 0;
    uint16_t _speed = 220;
    uint32_t _lastTick = 0, _deadAt = 0;
    bool     _dead = false;
};
