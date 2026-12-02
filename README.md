# P4 Panel — a self-updating dashboard for the Guition JC8012P4A1 (10.1", ESP32-P4)

Edit the YAML in this repo (or ask Claude to), push, and the panel updates itself over Wi-Fi.
No downloads, no cables, no Home Assistant needed.

```
 you / Claude ──push──▶ GitHub repo ──Actions──▶ ESPHome build ──▶ GitHub Pages
                                                                   firmware/manifest.json
 panel (every 5 min) ──checks manifest──▶ new version? ──download + install + reboot
```

## Repo layout
| Path | What | Edit? |
|---|---|---|
| `apps/` | **the apps**: each one = home widget + dock icon + page. `apps/index.yaml` lists them | **yes** |
| `apps/_template.yaml` | starting point for a new app | copy it |
| `core/ui.yaml` | home screen, status bar, dock, styles, events | yes |
| `core/theme.yaml` | colours, fonts (IBM Plex Sans Arabic), icons | yes |
| `core/regions.h` | cities for Settings > Region (weather, prayer times, time zone) | yes |
| `data/panel.json` | live lists: cities, colour themes, adhan voices. Panel applies it in ~3 min, **no new firmware** | **yes** |
| `wallpapers/` | home wallpaper (`wallpaper1.jpg`, replace it to change the picture) | yes |
| `sim/` | PC simulator: renders every screen to a picture | tool |
| `panel.yaml` | entry point for the real panel | settings only |
| `core/device.yaml` | touch, rotation, Wi-Fi radio, backlight glue | no |
| `core/network.yaml` | Wi-Fi hotspot backup, web page, internet time | no |
| `core/updates.yaml` | GitHub auto-update | no |
| `core/battery.yaml` | battery % in the status bar (GPIO52 ADC) | no |
| `hardware/` | display/touch/Wi-Fi for V1/V2/V3 boards | no |
| `components/gsl3680` | touch driver (from kvj/esphome via espcontrol, ESPHome licence) | no |
| `docs/HARDWARE.md` | full hardware reference: specs, pin map, variants, flashing, schematics | reference |

## Apps today
| App | Home widget | Page |
|---|---|---|
| الساعة | big clock + Gregorian + Hijri date | full-screen clock |
| الطقس | temperature, sky, max/min (open-meteo) | details |
| الصلاة | next prayer + countdown (aladhan) | all 6 times, next one highlighted, adhan on/off + 2 voices |
| ملاحظات | first open to-do + how many are left | to-do list: add / edit / tick done / delete, with date and time (Arabic/English keyboard) |
| المنبه | next alarm + time left | up to 6 alarms with week days and volume, ringing screen with stop / snooze 5 min |
| الإعدادات | — | Wi-Fi (keyboard, saved networks list), clock 12/24h, region, brightness, colour theme, wallpaper, sound volume, updates |

## One-time setup
1. Create a **public** GitHub repo and push this folder to it.
2. Repo → Settings → Pages → Source: **GitHub Actions**.
3. Run the workflow once (push anything). It prints the manifest URL and builds
   `p4-panel.factory.bin`.
4. Flash the factory image once over USB (panel's USB1 port, CH340 driver):
   - easiest: open https://web.esphome.io in Chrome → Connect → Install → pick `p4-panel.factory.bin`
   - or `esptool --chip esp32p4 --port COMx write-flash 0x0 p4-panel.factory.bin`
5. On first boot the Wi-Fi page opens on the panel: pick the network, type the password on the on-screen keyboard, press اتصال. (Backup: join the hotspot **P4-Panel-Setup** from a phone.)

From then on every push to `main` reaches the panel automatically.

## Giving it to someone else
Transfer the repo (or add them as collaborator) and connect their Claude to GitHub.
`CLAUDE.md` tells their Claude what it may and may not touch.
