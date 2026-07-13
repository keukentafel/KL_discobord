#pragma once
#include <FastLED.h>
#include "config.h"

// Wordt in main.cpp aangemaakt.
extern CRGB leds[NUM_LEDS];

// Zet (x,y) om naar de fysieke LED-index in de serpentine-string.
// x = kolom (0..W-1), y = rij (0..H-1), y=0 is bovenaan.
inline uint16_t XY(uint8_t x, uint8_t y) {
    uint8_t px = x;
    uint8_t py = y;
#if FLIP_X
    px = (MATRIX_WIDTH  - 1) - px;
#endif
#if FLIP_Y
    py = (MATRIX_HEIGHT - 1) - py;
#endif

    uint16_t i;
#if SERPENTINE
    if (py & 0x01) {
        // oneven rij loopt terug (rechts -> links)
        i = py * MATRIX_WIDTH + ((MATRIX_WIDTH - 1) - px);
    } else {
        i = py * MATRIX_WIDTH + px;
    }
#else
    i = py * MATRIX_WIDTH + px;
#endif
    return i;
}

inline void setPixel(int x, int y, const CRGB& c) {
    if (x < 0 || y < 0 || x >= MATRIX_WIDTH || y >= MATRIX_HEIGHT) return;
    leds[XY((uint8_t)x, (uint8_t)y)] = c;
}

inline void clearAll() {
    fill_solid(leds, NUM_LEDS, CRGB::Black);
}
