# KL_discobord

10×10 WS2811 RGB matrix (serpentine) op een ESP32. Menu met games + lichteffecten,
bediend met 3 knoppen en 2 schakelaars.

## Hardware
- 100 × WS2811 (DC5V) in serpentine, 10 kolommen × 10 rijen
- Voeding: 5 V, min. 8–10 A. Stroom injecteren aan begin **én** eind van de string.
- Data via levelshifter (3,3 V → 5 V) aanbevolen.

### Pinout (aanpasbaar in `src/config.h`)
| Functie            | GPIO |
|--------------------|------|
| LED data           | 13   |
| Knop A (zijkant)   | 32   |
| Knop B (zijkant)   | 33   |
| Knop C (onderkant) | 25   |
| Schakelaar S1      | 26   |
| Schakelaar S2      | 27   |

Knoppen en schakelaars tussen de GPIO en **GND** (interne pull-up wordt gebruikt).

## Besturing
**Menu**
- S1: categorie — uit = Games, aan = Lichteffecten
- Knop A / B: vorige / volgende
- Knop C: kiezen (kort). Lang indrukken (>0,8 s) tijdens een game/effect = terug naar menu

**Snake**: A = draai links, B = draai rechts

## Kalibreren op de echte matrix (2 dingen)
1. **Kleur**: als rood niet rood is, pas `LED_COLOR_ORDER` in `config.h` aan (RGB → GRB → BRG).
2. **Oriëntatie**: klopt de XY-richting niet, zet `FLIP_X` / `FLIP_Y` op 1, of `SERPENTINE` op 0.

## Build
```
pio run            # compileren
pio run -t upload  # flashen
pio device monitor # seriële monitor (115200)
```

## Nog te doen
- Tetris (A/B = links/rechts, C-kort = draaien, C-lang = snel vallen — na de menu-terug-actie herzien)
- Meer lichteffecten (WLED-effecten porteren)
- Functie voor schakelaar S2 (helderheid / geluid / auto-demo)
