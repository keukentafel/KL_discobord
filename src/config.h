#pragma once

// ======================= MATRIX =======================
#define MATRIX_WIDTH    10
#define MATRIX_HEIGHT   10
#define NUM_LEDS        (MATRIX_WIDTH * MATRIX_HEIGHT)

// ======================= LED / FASTLED =======================
#define LED_PIN         13
#define LED_CHIPSET     WS2811
// LET OP: WS2811 nodes zijn vaak GEEN RGB. Test op de matrix:
// rood moet rood zijn. Zo niet -> probeer GRB of BRG.
#define LED_COLOR_ORDER RGB
#define DEFAULT_BRIGHTNESS 80   // 0-255, start laag i.v.m. voeding

// ======================= SERPENTINE ORIENTATIE =======================
// Serpentine = rij 0 heen, rij 1 terug, enz.
// Klopt links/rechts of boven/onder niet na test? Zet deze op 1.
#define SERPENTINE   1
#define FLIP_X       0
#define FLIP_Y       0

// ======================= KNOPPEN (naar GND, INPUT_PULLUP) =======================
#define PIN_BTN_A    32   // zijkant  -> vorige / links / draai links
#define PIN_BTN_B    33   // zijkant  -> volgende / rechts / draai rechts
#define PIN_BTN_C    25   // onderkant-> select / actie (lang indrukken = terug)

// ======================= SCHAKELAARS =======================
#define PIN_SW1      26   // categorie: uit=Games, aan=Lichteffecten
#define PIN_SW2      27   // nog vrij (later invullen)
