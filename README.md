# Cable Endurance Bench

Control firmware for a **cable endurance test bench**: repeated flexion cycles on
crimped cable samples. The operator enters the test parameters on a keypad, the OLED
shows the cycles remaining and the estimated time, and a stepper motor drives the
lever through a reciprocating flexion cycle — with emergency stop, guard interlock
and hold-to-run enforced in the motion loop.

Designed during a final-year internship at **COFAT** (automotive wiring-harness
manufacturer). The bench replaces a manual ±45° bending test, where results depended
on the operator's hand and could not be repeated.

---

## Why the bench exists

A crimped connection (*sertissage*) fails progressively: repeated bending fatigues
the crimp until resistance rises and the joint opens. The manual test — a technician bending the lug
by hand a number of times — has three problems that matter in series production:

- **No repeatability.** Two operators produce two different strain histories.
- **No traceability.** Cycles are counted by hand, if at all.
- **No throughput.** 500 cycles per sample, times three samples, times every batch.

The bench automates the motion and counts it, so a crimp is qualified by a number
instead of an opinion.

## Bench specification

Taken from the project requirements document:

| Item | Requirement |
|---|---|
| Motion | reciprocating flexion, sinusoidal |
| Amplitude | ±15 mm to ±40 mm, adjustable (tolerance ±1 mm) |
| Frequency | 1 Hz nominal, adjustable |
| Cycles per test | 500 minimum, operator-set |
| Samples | 3 simultaneous minimum |
| Safety | emergency stop, guard interlock, lockable cover |
| Footprint / mass | ≤ 0.5 × 0.5 × 0.4 m, ≤ 50 kg |

The mechanical design (SolidWorks), the electrical schematic and the PCB (Proteus
ISIS/ARES) were part of the same project. **This repository is the firmware only.**

---

## What the firmware does

1. On boot the OLED prints `SYSTEM READY`.
2. The keypad prompts for four parameters, each with a bounded number of digits:
   cycles (4), angle in degrees (3), speed in % (3), interval between cycles in ms (5).
   Bounding the entry is what stops a mistyped value from driving the motor to a
   position the mechanics cannot reach.
3. The cycle then repeats until the count is exhausted:

   ```
   +angle  →  −2 × angle  →  +angle
   ```

   The lever sweeps from one extreme to the other and back, so the net rotation per
   cycle is zero — the arm always restarts from the same position, which is what makes
   cycle *n* and cycle *n+1* mechanically identical.
4. While running, the OLED shows `Cycles:` (remaining) and `Est:` (estimated time
   left, in min : s), recomputed from the step count and the interval.
5. At the end the motor windings are de-energised and the yellow LED marks completion.

Angle resolution comes from the motor itself: a 1.8°/step full-step sequence gives
200 steps per revolution, and the angle is converted to an integer step count
(`angle / 1.8`, rounded), so the same command always produces the same travel.

## Safety chain

Four inputs, polled inside the step loop — the motor stops before the next step can
be issued, never mid-pulse:

| Input | Pin | Behaviour |
|---|---|---|
| Emergency stop | PB12 | motor de-energised, red LED; stays blocked while the button is held |
| Guard / gate switch | PB13 | motion blocked while the cover is open, red LED |
| STOP | PB11 | motion blocked while pressed, red LED |
| START | PB10 | **hold-to-run**: no step is issued unless START is asserted |

LEDs: green = running, red = stopped or fault, yellow = test finished.

## Firmware layout

| Module | File | Responsibility |
|---|---|---|
| Main / init | `Core/Src/main.c` | HAL init, clock, I²C1, TIM3 PWM, GPIO map, parameter capture |
| Stepper | `Core/Librerias/stepper.c` | full-step sequencing, direction, speed (PWM on the driver enables), cycle execution, safety polling, OLED status |
| Keypad | `Core/Librerias/keypad.c` | 4×3 matrix scan with debounce, `KEYPAD_GetInt()` numeric entry with digit limit |
| OLED | `Core/Librerias/SSD1306.c` | SSD1306 over I²C1: init sequence, page addressing, text, clear |
| Fonts / bitmaps | `Core/Librerias/fonts.c`, `imagenes.h` | bitmap font and image tables in flash |
| Timing | `Core/Librerias/delays.c` | millisecond delays on SysTick |

Speed is set by PWM duty on the driver enable pins (TIM3 CH3/CH4 → PB0/PB1), not by
changing the step interval — the step timing stays fixed at 2 ms, which keeps the
motion profile constant across speeds and leaves the current limit to the driver.

## Pin map

| Function | Pins |
|---|---|
| OLED (I²C1, 100 kHz) | PB6 SCL, PB7 SDA |
| Keypad rows A–D | PA3, PA4, PA5, PA6 (outputs) |
| Keypad columns 1–3 | PA0, PA1, PA2 (inputs, pull-up) |
| Stepper IN1–IN4 | PB3, PB4, PB5, PB8 |
| Stepper EN1 / EN2 (PWM) | PB0 / PB1 (TIM3 CH3/CH4) |
| START / STOP | PB10 / PB11 (inputs, pull-up) |
| Emergency stop / gate | PB12 / PB13 (inputs, pull-up) |
| LEDs red / green / yellow | PA8 / PA9 / PA10 |

Every pin above is configured in code and visible in `OLED_BLUE.ioc`, so the wiring is
reproducible in CubeMX rather than living in a notebook.

## Build & flash

Standard STM32CubeIDE project, no external libraries beyond ST's HAL and CMSIS:

1. **File → Open Projects from File System** → select this folder.
2. Build (`Ctrl+B`), then **Run** to flash over ST-Link.

The core runs from the internal HSI at **8 MHz** — no PLL is configured. That is
sufficient for a step loop timed in milliseconds, and it was left alone because the
timing behaviour was already validated on the bench.

---

## Validation

Reported from bench runs during the internship:

- Several test series of 500 cycles completed with repeatable travel.
- Emergency stop interrupts the cycle immediately, at step granularity.
- No driver overheating observed across a full series.
- Motion blocked as expected with the guard open, and START released.

## Limitations — read before reusing

- **The emergency stop is not latched.** Releasing the button resumes the run. A real
  machine must latch the fault and require an explicit reset; this is the first change
  I would make.
- **The architecture is a blocking superloop, not real-time.** The delivered bench
  design moves the same modules onto FreeRTOS tasks (input, safety, motor, display,
  LED) with queues and priorities; this repository is the single-loop prototype that
  established the drivers and the safety logic.
- **Speed is a PWM duty on the enables**, which varies the effective motor current
  rather than the acceleration profile — acceptable for slow flexion, wrong for
  anything that needs controlled ramps.
- **No data logging.** Cycle counts live only on the display; the requirement's next
  revisions were a current sensor, SD-card logging and remote supervision.

## Not in this repository

The full internship report, the SolidWorks assembly, the Proteus schematic and the PCB
files are not published here — they contain customer process information. What is here
is the firmware, complete and buildable.

**Stack:** C · STM32F103C8T6 · STM32 HAL · STM32CubeIDE · I²C · TIM PWM · GPIO

## License

MIT — see `LICENSE`.
