# beetroot-safe-module-03

Electronic PIN-code safe lock on the **STM32F411CEU6** (Black Pill board). STM32CubeMX + CMake + HAL.

Digits are selected by turning the encoder and entered by pressing its button. The selected digit is shown on a 7-segment display, while the LEDs show entry progress and the number of attempts left. If the code is correct, the relay is switched on.

## Components

| Component | Qty |
|---|---|
| U1 — STM32F411CEU6, Black Pill board | 1 |
| U2 — KY-040 rotary encoder | 1 |
| U3 — BLS-1106BB 7-segment display (1 digit, common anode) | 1 |
| D1–D4 — Green LED | 4 |
| D5–D7 — Red LED | 3 |
| K1 — 5V relay module with JQC-3F 05VDC-C relay (pins VCC, GND, IN) | 1 |
| Q1 — 2N2222A NPN transistor | 1 |
| R1–R8 — 220 Ω resistor | 8 |
| R9–R15 — 1 kΩ resistor | 7 |
| R16 — 1 kΩ resistor | 1 |
| R17 — 10 kΩ resistor | 1 |

## Wiring diagram

```
                                              ┌──────────────────────────────┐
                                              │  U1  STM32F411CEU6 Black Pill│
                                              │                              │
  POWER (shared rails)                        │                              │
  ═══ 3V3 ════════════════════════════════════┤ 3V3                          │
  ═══ 5V ═════════════════════════════════════┤ 5V    (from USB)             │
  ═══ GND ════════════════════════════════════┤ GND                          │
                                              │                              │
  U2  KY-040 encoder                          │                              │
  ┌──────────┐                                │                              │
  │        + ├──── 3V3                        │                              │
  │      GND ├──── GND                        │                              │
  │      CLK ├────────────────────────────────┤ PA6   TIM3_CH1               │
  │       DT ├────────────────────────────────┤ PA7   TIM3_CH2               │
  │       SW ├────────────────────────────────┤ PB0   ENC_SW (Pull-up)       │
  └──────────┘                                │                              │
                                              │                              │
  U3  BLS-1106BB display                      │                              │
  ┌──────────┐                                │                              │
  │  3,8 COM ├──── 3V3                        │                              │
  │      7 A ├──R1[220 Ω]─────────────────────┤ PB3   SEG_A                  │
  │      6 B ├──R2[220 Ω]─────────────────────┤ PB4   SEG_B                  │
  │      4 C ├──R3[220 Ω]─────────────────────┤ PB5   SEG_C                  │
  │      2 D ├──R4[220 Ω]─────────────────────┤ PB6   SEG_D                  │
  │      1 E ├──R5[220 Ω]─────────────────────┤ PB7   SEG_E                  │
  │      9 F ├──R6[220 Ω]─────────────────────┤ PB8   SEG_F                  │
  │     10 G ├──R7[220 Ω]─────────────────────┤ PB9   SEG_G                  │
  │     5 DP ├──R8[220 Ω]─────────────────────┤ PB10  SEG_DP                 │
  └──────────┘                                │                              │
                                              │                              │
  Green LEDs (entry progress)                 │                              │
  GND ──|◀── D1 ──R9[1 kΩ]────────────────────┤ PB12  LED_G1                 │
  GND ──|◀── D2 ──R10[1 kΩ]───────────────────┤ PB13  LED_G2                 │
  GND ──|◀── D3 ──R11[1 kΩ]───────────────────┤ PB14  LED_G3                 │
  GND ──|◀── D4 ──R12[1 kΩ]───────────────────┤ PB15  LED_G4                 │
                                              │                              │
  Red LEDs (attempts)                         │                              │
  GND ──|◀── D5 ──R13[1 kΩ]───────────────────┤ PA1   LED_R1                 │
  GND ──|◀── D6 ──R14[1 kΩ]───────────────────┤ PA2   LED_R2                 │
  GND ──|◀── D7 ──R15[1 kΩ]───────────────────┤ PA3   LED_R3                 │
                                              │                              │
  K1  JQC-3F 05VDC-C relay module             │                              │
  ┌──────────┐                                │                              │
  │      VCC ├──── 5V                         │                              │
  │      GND ├──── GND                        │                              │
  │       IN ├────┐                           │                              │
  └──────────┘    │ C                         │                              │
                ┌─┴──┐                        │                              │
   Q1 2N2222A   │    ├B──┬──R16[1 kΩ]─────────┤ PA8   RELAY                  │
                └─┬──┘   │                    │                              │
                  │ E  R17[10 kΩ]             │                              │
                  │      │                    │                              │
           GND ───┴──────┘                    │                              │
                                              └──────────────────────────────┘
```

## How it works

### Indication

| Event | Green D1–D4 | Red D5–D7 | Display | Relay |
|---|---|---|---|---|
| Startup | all off | all on (3) | `0` | off |
| Encoder turned | — | — | selected digit 0–9 | — |
| Button pressed (digit entered) | +1 on | — | `0` (encoder resets) | — |
| 4 digits, correct code | **all blinking** | all off | off | **on** |
| 4 digits, wrong code | all off | −1 off | `0` | off |
| 3 failed attempts | all off | **all blinking** | off | off |

The PIN code is set in `main.c`: `.pin_code = {1, 7, 1, 5}`.

### States

```
                 ┌───────────────────────────────┐
                 │ press, fewer than 4 digits    │
                 ▼                               │
  start    ┌───────────┐                         │
 ─────────▶│   ENTER   │─────────────────────────┘
           │ code entry│
           └───────────┘
             │       │  ▲
  4 digits,  │       │  │ 4 digits, wrong code,
 code correct│       │  │ attempts left > 0
             │       └──┘
             ▼          │ 4 digits, wrong code,
     ┌────────────┐     │ attempts left = 0
     │  UNLOCKED  │     ▼
     │ relay on   │   ┌────────────┐
     │ green LEDs │   │   LOCKED   │
     │ blinking   │   │ red LEDs   │
     └────────────┘   │ blinking   │
                      └────────────┘
     UNLOCKED and LOCKED persist until the board is reset.
     The encoder and button are ignored in these states.
```
