#pragma once
#include "Matrix.h"

// Simpele lichteffecten. Later uit te breiden met geporteerde WLED-effecten.

inline void effectRainbow() {
    uint8_t t = millis() / 20;
    for (uint8_t y = 0; y < MATRIX_HEIGHT; y++)
        for (uint8_t x = 0; x < MATRIX_WIDTH; x++)
            leds[XY(x, y)] = CHSV(t + (x + y) * 12, 255, 255);
}

inline void effectFire() {
    for (uint8_t x = 0; x < MATRIX_WIDTH; x++)
        for (uint8_t y = 0; y < MATRIX_HEIGHT; y++) {
            uint8_t heat = inoise8(x * 40, (MATRIX_HEIGHT - y) * 40 + millis() / 3);
            heat = qsub8(heat, (MATRIX_HEIGHT - 1 - y) * 12);  // bovenaan koeler
            leds[XY(x, y)] = HeatColor(heat);
        }
}

inline void effectSparkle() {
    fadeToBlackBy(leds, NUM_LEDS, 40);
    if (random8() < 80) leds[random16(NUM_LEDS)] = CHSV(random8(), 200, 255);
}
