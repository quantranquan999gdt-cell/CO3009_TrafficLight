# STM32 Traffic Light Control System (CO3009)

A cooperative-scheduler and Finite State Machine (FSM) based two-way traffic light controller built on **STM32 XNUCLEO-F103RB** with Grove Shield, featuring automatic phase cycling, manual lane switching, amber flashing warning, runtime duration tuning, I2C LCD 16x2 status display, and DHT20 environmental monitoring.

---

## 1. Key Features

- **$O(1)$ Cooperative Scheduler:** Driven by `TIM2` hardware interrupt at a 10 ms system tick (`64 MHz` SYSCLK, `PSC = 6399`, `ARR = 99`), supporting periodic and one-shot tasks.
- **4 Operating Modes (FSM Architecture):**
  - **Automatic Mode (Default):** Cycles two intersections with countdown display (`RED = 11s`, `GREEN = 7s`, `AMBER = 4s` by default).
  - **Manual Mode:** Freezes the current phase and allows on-demand lane switching with a safe amber transition (`time_amber` seconds).
  - **Flash Amber Mode:** Synchronously blinks both traffic lights in amber (`500 ms` half-period) for low-traffic/warning operation.
  - **Tuning Mode:** Adjusts `GREEN`, `AMBER`, and `RED` durations at runtime while maintaining the safety invariant `RED = GREEN + AMBER`.
- **Non-Blocking DHT20 Telemetry:** Reads temperature and humidity via I2C1 and temporarily switches the LCD view for 6 seconds using a one-shot scheduler task without interrupting traffic light transitions.
- **Software Button Debouncing:** 3-sample digital filter for 4 Active-LOW push buttons with short-press and 1-second long-press (`100 ticks`) detection.

---

## 2. Hardware Configuration

| Component | Interface / Pins | Configuration / Verified Notes |
| :--- | :--- | :--- |
| **MCU Board** | STM32F103RB (XNUCLEO-F103RB) | HSI + PLL @ 64 MHz, `TIM2` = 10 ms tick |
| **Traffic Light 1 & 2** | `GPIOB` (`TL1_A/B`, `TL2_A/B` — Grove `D3–D4`, `D5–D6`) | 2-bit encoded GPIO Output Push-Pull |
| **LCD 16x2 (I2C)** | `I2C1` (100 kHz, 7-bit) | Verified I2C Address: **`0x21`** |
| **DHT20 Sensor** | `I2C1` (shared bus) | Periodic sampling every `1000 ms` |
| **4 Push Buttons** | `BTN_1..BTN_4` (Grove `D7–D10`) | **Active LOW** (`GPIO_PIN_RESET`), `NUM_BUTTONS = 4` |

### 2-Bit Traffic Light Encoding (`Core/Inc/traffic_light.h`)

| Light State | `PIN_A` | `PIN_B` |
| :--- | :---: | :---: |
| `LIGHT_OFF` | `0` (`RESET`) | `0` (`RESET`) |
| `LIGHT_GREEN` | `1` (`SET`) | `0` (`RESET`) |
| `LIGHT_AMBER` | `0` (`RESET`) | `1` (`SET`) |
| `LIGHT_RED` | `1` (`SET`) | `1` (`SET`) |

---

## 3. Button Mapping & Operation Guide

*Short press = tap; Long press (`p`) = hold for **1 second**.*

| Button | Hardware Key | Automatic Mode | Manual Mode | Flash Amber | Tuning Mode |
| :--- | :---: | :--- | :--- | :--- | :--- |
| **B0** (`BTN_1`) | `<` (`D7`) | Hold 1s: Enter **Manual** | Tap: Switch lane<br>Hold 1s: Back to **Auto** | — | Tap: Cycle `[G]` / `[Y]` / `[R]`<br>Hold 1s: **Save (`Set`)** |
| **B1** (`BTN_2`) | `A` (`D8`) | Hold 1s: Enter **Tuning** | — | — | Hold 1s: Exit to **Auto** |
| **B2** (`BTN_3`) | `Print` (`D9`) | Hold 1s: Enter **Flash Amber** | — | Hold 1s: Back to **Auto** | Tap: Increment (`+1s`) |
| **B3** (`BTN_4`) | `F5` (`D10`) | Tap: Show **DHT20** (6s) | — | — | Tap: Decrement (`-1s`) |

> **Saving in Tuning Mode:** Adjust durations so that `R = G + Y`, hold **`B0` (`<`)** for 1 second to commit (`B0pSet`), then hold **`B1` (`A`)** for 1 second to return to Automatic mode with the updated timings.

---

## 4. Software Architecture & Scheduler Tasks

### Task Schedule (`Core/Src/main.c`)

| Task Function | Initial Delay | Period | Effective Interval | Responsibility |
| :--- | :---: | :---: | :---: | :--- |
| `button_reading` | `0` | `1` | `10 ms` | Debounce and detect short/long presses |
| `timer_run` | `0` | `1` | `10 ms` | Update software timers |
| `fsm_run` | `0` | `2` | `20 ms` | Dispatch active mode FSM (`Auto` / `Manual` / `Tuning`) |
| `lcd_update_task` | `5` | `20` | `200 ms` | Refresh 16x2 LCD display |
| `dht20_read_task` | `10` | `100` | `1000 ms` | Poll DHT20 temperature & humidity |
| `hide_dht_display_oneshot` | `600` | `0` | `6000 ms` (one-shot) | Revert LCD from DHT20 screen back to Auto countdown |

### Project Structure

```text
Core/
├── Inc/
│   ├── main.h
│   ├── global.h
│   ├── scheduler.h
│   ├── software_timer.h
│   ├── button.h
│   ├── traffic_light.h
│   ├── lcd.h
│   ├── dht20.h
│   ├── fsm_automatic.h
│   ├── fsm_manual.h
│   └── fsm_tuning.h
└── Src/
    ├── main.c
    ├── global.c
    ├── scheduler.c
    ├── software_timer.c
    ├── button.c
    ├── traffic_light.c
    ├── lcd.c
    ├── dht20.c
    ├── fsm_automatic.c
    ├── fsm_manual.c
    └── fsm_tuning.c
```

---

## 5. Build & Flash Instructions

1. Open the project in **STM32CubeIDE** (`File` -> `Open Projects from File System...`).
2. Connect the **XNUCLEO-F103RB** board via ST-Link USB.
3. Build the firmware with `Ctrl + B` (verify `0 errors`).
4. Flash and run with `Ctrl + F11`.

---

## 6. Demo & Team Information

- **Demo Video:** `[Insert YouTube / Google Drive Link Here]`
- **Course:** CO3009 — Microcontrollers (HCMUT-VNU-HCM, Class CC02)
- **Team Members:**
  - `[Member 1 Name — Student ID]`
  - `[Member 2 Name — Student ID]`
  - `[Member 3 Name — Student ID]`
