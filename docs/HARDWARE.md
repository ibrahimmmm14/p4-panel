# Hardware reference — Guition JC8012P4A1C_I_W_Y1 (10.1" ESP32-P4 panel)

Everything known about the physical panel this repo runs on. Vendor files are in
[`docs/hardware/`](hardware/) (from the Guition/JCZN download package, www.jczn1688.com).

## This unit
| | |
|---|---|
| Rear label | `SKU:10153002-V3 (2645)` · `P4-10.1 inch Capacitive touch` · `Models: JC8012P4A1C_I_W_Y1` · `Resolution 800*1280` |
| Variant | **V3** = "new panel" (case code 2645 ≥ 2628) + ESP32-P4 **v3.x production silicon** → `hardware/jc8012p4a1-v3.yaml` |
| `_Y1` suffix | capacitive touch **with battery** connector/circuit (`_Y` = touch without battery) |

### Variant cheat-sheet
| Variant | How to recognise | Display init | P4 chip | Config file |
|---|---|---|---|---|
| V1 "old panel" | case code ≤ 2627 | ESPHome built-in `model: JC8012P4A1` | engineering sample (v1.x) | `jc8012p4a1-v1.yaml` |
| V2 "new panel" | label "V2", case code ≥ 2628 | custom JD9365 init (see below) | engineering sample | `jc8012p4a1-v2.yaml` |
| V3 | label "V3" / vendor "P4V3x" firmware | custom JD9365 init | **v3.x production** | `jc8012p4a1-v3.yaml` |

If unsure, the boot log / `esptool chip-id` prints the chip revision (v3.x → V3).

## Specifications ([spec PDF](hardware/JC8012P4A1-specifications-v1.1.pdf))
| Item | Value |
|---|---|
| Main SoC | **ESP32-P4** dual-core RISC-V @ 360–400 MHz, 768 KB HP L2MEM, 32 KB LP SRAM, 128 KB ROM |
| PSRAM / Flash | 32 MB PSRAM (hex mode, 200 MHz) / 16 MB QIO flash (W25Q128) |
| Wireless | **ESP32-C6** co-processor (Wi-Fi 6 2.4 GHz + BLE 5) over **SDIO** via ESP-Hosted — the P4 has no radio of its own |
| Display | 10.1" IPS TFT, **800×1280** native portrait (used as 1280×800 landscape), 24-bit colour, driver **JD9365**, MIPI-DSI 2-lane |
| Active area / module | 216.58 × 135.36 mm / 242.80 × 158.70 mm ([drawing](hardware/mechanical/JC8012P4A1-dimensions.pdf)) |
| Touch | Capacitive, controller **GSL3680** (I²C) |
| Microphone | **MSM381A3729H9CP** analog MEMS mic → ES8311 MIC1 input (schematic also routes ES7210 nets for an optional mic-array ADC) |
| Speaker | **ES8311** DAC → **NS4150** 3 W class-D amp (powered from battery rail) → speaker connector CN3 (SPEAKER_P/N) |
| Camera | **OV02C10** 2 MP sensor on MIPI-CSI 2-lane (FPC5, 15-pin 0.3 mm), SCCB on the shared I²C bus, CSI_IO0/CSI_IO1 control lines |
| RTC | **RX8025T** + CR1220 backup cell |
| Storage | micro-SD (TF) slot, 4-bit SDMMC |
| Battery (`_Y1`) | 1-cell Li-ion on CN1 (BAT+/BAT−), **IP5306** charger + 5 V boost (charges from USB, runs the panel on battery), power key SW1 on IP5306 KEY |
| Other | WS2812 RGB LED, BOOT + RESET buttons |
| Power | 5 V, ~700 mA (supply ≥ 600 mA when flashing), weight ~550 g, −20…70 °C |

## Pin map (from the [schematic](hardware/schematic/JC8012P4A1-schematic.pdf))
| Function | ESP32-P4 GPIO | Notes |
|---|---|---|
| Display reset | GPIO27 | MIPI-DSI on dedicated DSI pins; DSI PHY powered from internal LDO ch.3 @ 2.5 V |
| Backlight PWM (`LCD_PWM`) | GPIO23 | LEDC, 20 kHz to avoid whine |
| Touch I²C SDA / SCL | GPIO7 / GPIO8 | shared `ES_I2C` bus: touch, ES8311, RTC, camera SCCB |
| Touch INT / RST | GPIO21 / GPIO22 | GSL3680 |
| ESP32-C6 SDIO CMD / CLK | GPIO19 / GPIO18 | |
| ESP32-C6 SDIO D0–D3 | GPIO14, 15, 16, 17 | |
| ESP32-C6 reset (`C6_CHIP_PU`) | GPIO54 | |
| Audio I²S MCLK / SCLK / LRCK | GPIO13 / GPIO12 / GPIO10 | |
| Audio I²S DSDIN (to codec) / SDOUT (from codec) | GPIO9 / GPIO11 | |
| Speaker amp enable (`PA_CTRL`) | GPIO20 | |
| micro-SD (SDMMC slot 0) | GPIO39–44 (D0–D3, CLK, CMD) | powered from LDO VO4 |
| WS2812 LED | GPIO26 | |
| Battery voltage | GPIO52 (ADC) | BAT+ through 68 kΩ / 100 kΩ divider → Vbat = Vadc × 1.68 (`core/battery.yaml`) |
| UART0 TX / RX (USB-C via CH340) | GPIO37 / GPIO38 | ESPHome: `logger.hardware_uart: UART0` |
| BOOT button | GPIO35 (BOOTMODE) | hold while resetting to enter download mode |
| Expansion FPC3 | GPIO2, 3, 4, 5, 45, 46, 47, 48 + I²C + 3V3/GND | |
| Expansion FPC4 | GPIO28, 29, 30, 31, 32, 33, 34 + 3V3/GND | |

Schematic sheets: [power](hardware/schematic/1_PWR.png) · [LCD](hardware/schematic/2_LCD.png) ·
[ESP32-P4](hardware/schematic/3_ESP32-P4.png) · [connectors/touch/SD/camera/RTC](hardware/schematic/4_CONN.png) ·
[ESP32-C6](hardware/schematic/5_ESP32-C6.png) · [USB](hardware/schematic/6_USB.png) · [codec/speaker](hardware/schematic/7_CODEC.png)

## Display timings (V2/V3)
2 lanes @ 840 Mbps, pclk 70 MHz, RGB565, HSYNC pw/bp/fp = 20/20/40, VSYNC pw/bp/fp = 4/10/30.
Vendor init sequence: [`hardware/display/JD9365-init-sequence-800x1280-2lane.txt`](hardware/display/JD9365-init-sequence-800x1280-2lane.txt)
(already converted to ESPHome in `hardware/jc8012p4a1-v3.yaml`).

## Flashing over USB (only needed once, or to recover)
- Use the **USB1** port, install the **CH340** driver on Windows, use a 5 V supply ≥ 600 mA.
- Easiest: https://web.esphome.io in Chrome/Edge → Connect → Install → `p4-panel.factory.bin`
  (download: `https://<owner>.github.io/<repo>/firmware/p4-panel.factory.bin`).
- Vendor tool: *Flash Download Tool 3.9.7* → chip **ESP32-P4** → file at **0x0000**, SPI 80 MHz, **QIO**, baud 1152000 → START
  ([screenshots](hardware/flashing/)).
- CLI: `esptool --chip esp32p4 --port COMx write-flash 0x0 p4-panel.factory.bin`.
- If the port won't connect: hold **BOOT**, tap **RESET**, release BOOT.
- The ESP32-C6 ships with ESP-Hosted slave firmware (vendor `JC-C6-slave_v2.3.2.bin`); it does not need flashing for this project.

## Known quirks
- DSI has no hardware rotation; LVGL rotates in software (PPA-accelerated) — `lvgl.rotation: 90`.
- Touch X axis is mirrored relative to the panel (`mirror_x: true`).
- ESP-Hosted with a memory pool can fail to boot on P4 display builds → `CONFIG_ESP_HOSTED_USE_MEMPOOL: n`.
- Large firmware + HTTPS checks need `CONFIG_ESP_MAIN_TASK_STACK_SIZE: 8192` and a 60 s task watchdog.
- Wired up in this repo: display, touch, Wi-Fi, backlight, battery %.
- Not yet wired up: speaker/mic (ES8311 on I²S + I²C addr 0x18, amp enable GPIO20), camera (OV02C10 — ESPHome has no CSI camera support yet), SD card, RTC, WS2812.

## Vendor software (not in this repo)
The vendor package also contains ESP-IDF 5.5.4 / 6.0.2 demos (LVGL v8/v9, `esp_brookesia_phone`,
xiaozhi AI assistant, USB extended screen, MJPEG video) and Arduino examples. Useful drivers live in
`common_components/` there: `esp_lcd_jd9365`, `esp_lcd_touch_gsl3680`, `bsp_extra`, `esp_cam_sensor`.
Community references: jtenniswood/espcontrol (ESPHome device configs for V1/V2/V3),
Home Assistant forum thread "JC8012P4A1 Guition ESP32-P4 / ESP32-C6".
