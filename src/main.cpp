#include <FastLED.h>
#include "config.h"
#include "Matrix.h"
#include "Input.h"
#include "Snake.h"
#include "Effects.h"

CRGB leds[NUM_LEDS];

Button btnA, btnB, btnC;
Switch sw1, sw2;
Snake  snake;

enum AppState { MENU, RUNNING };
enum Category { CAT_GAMES, CAT_EFFECTS };

AppState state       = MENU;
int      menuIndex   = 0;      // huidige keuze in het menu
Category activeCat   = CAT_GAMES;
int      activeItem  = 0;      // wat er nu draait

const int GAMES_COUNT   = 1;   // Snake        (Tetris volgt)
const int EFFECTS_COUNT = 3;   // Rainbow, Fire, Sparkle

Category currentCategory() { return sw1.on() ? CAT_EFFECTS : CAT_GAMES; }
int itemCount(Category c)  { return c == CAT_GAMES ? GAMES_COUNT : EFFECTS_COUNT; }

// ---- Menu tekenen: icoon van gekozen item + positie-stipjes onderaan ----
void drawMenu(Category cat, int idx) {
    clearAll();
    if (cat == CAT_GAMES) {
        // Snake-icoon
        setPixel(3, 5, CRGB(0, 120, 0)); setPixel(4, 5, CRGB(0, 120, 0));
        setPixel(5, 5, CRGB(0, 255, 0)); setPixel(6, 4, CRGB::Red);
    } else {
        if (idx == 0)                        // rainbow
            for (int x = 0; x < MATRIX_WIDTH; x++) leds[XY(x, 4)] = CHSV(x * 25, 255, 255);
        else if (idx == 1) {                 // fire
            setPixel(4, 6, CRGB::Orange); setPixel(5, 6, CRGB::Red);
            setPixel(5, 5, CRGB::Yellow); setPixel(4, 5, CRGB::OrangeRed);
        } else {                             // sparkle
            setPixel(2, 3, CRGB::White); setPixel(6, 6, CRGB::Cyan);
            setPixel(7, 2, CRGB::Magenta); setPixel(3, 7, CRGB::Yellow);
        }
    }
    int n = itemCount(cat);
    int startx = (MATRIX_WIDTH - n) / 2;
    for (int i = 0; i < n; i++)
        setPixel(startx + i, MATRIX_HEIGHT - 1, i == idx ? CRGB::White : CRGB(30, 30, 30));
}

void setup() {
    FastLED.addLeds<LED_CHIPSET, LED_PIN, LED_COLOR_ORDER>(leds, NUM_LEDS);
    FastLED.setBrightness(DEFAULT_BRIGHTNESS);
    FastLED.setCorrection(TypicalLEDStrip);

    btnA.begin(PIN_BTN_A); btnB.begin(PIN_BTN_B); btnC.begin(PIN_BTN_C);
    sw1.begin(PIN_SW1);    sw2.begin(PIN_SW2);

    random16_set_seed(analogRead(34) ^ millis());
}

void loop() {
    btnA.update(); btnB.update(); btnC.update();

    if (state == MENU) {
        Category cat = currentCategory();
        static Category lastCat = cat;
        if (cat != lastCat) { lastCat = cat; menuIndex = 0; }  // categorie gewisseld

        int n = itemCount(cat);
        if (btnA.pressed()) menuIndex = (menuIndex - 1 + n) % n;
        if (btnB.pressed()) menuIndex = (menuIndex + 1) % n;
        if (btnC.pressed()) {
            activeCat  = cat;
            activeItem = menuIndex;
            state      = RUNNING;
            if (cat == CAT_GAMES && activeItem == 0) snake.reset();
        }
        drawMenu(cat, menuIndex);
    }
    else {  // RUNNING
        // Lang op C = terug naar menu
        if (btnC.isDown() && btnC.heldMs() > 800) {
            state = MENU;
            while (btnC.isDown()) { btnC.update(); }  // wacht tot losgelaten
            btnA.clearEdges(); btnB.clearEdges(); btnC.clearEdges();
        }
        else if (activeCat == CAT_GAMES) {
            if (btnA.pressed()) snake.turnLeft();
            if (btnB.pressed()) snake.turnRight();
            snake.update();
            snake.draw();
        }
        else {
            switch (activeItem) {
                case 0:  effectRainbow(); break;
                case 1:  effectFire();    break;
                default: effectSparkle(); break;
            }
        }
    }

    FastLED.show();
    delay(15);  // ~60 fps
}
