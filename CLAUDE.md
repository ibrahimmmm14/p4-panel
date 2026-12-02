# Instructions for Claude (or any AI) editing this repo

This repo IS the software of a physical 10.1" touch panel (Guition JC8012P4A1, ESP32-P4,
1280x800 landscape, Arabic UI). Every push to `main` is built by GitHub Actions and the panel
installs it over Wi-Fi by itself within ~1 minute of the build finishing (it reboots once).
Nobody can plug in a USB cable, so a broken build is harmless but a firmware that
boots and then can't reach Wi-Fi is NOT. Be careful.

## How the UI is organised: apps
The panel works like a small OS. Every feature is an **app** = one file in `apps/`:
1. a **widget card** on the home screen (tap -> opens the app),
2. an **icon in the bottom dock** (tap -> opens the app),
3. its own **page** with a back button (top right) that returns to the home screen.

`apps/index.yaml` lists the apps; its order = order on the home screen and dock (right to left).
**To add a feature, add an app**: copy `apps/_template.yaml` to `apps/<name>.yaml`, edit, and add one
line to `apps/index.yaml`. Do not put app code anywhere else.

Shared pieces apps use:
- `_parts/card.yaml`, `_parts/dock_item.yaml`, `_parts/app_header.yaml` — the standard widget, dock icon, page header.
- Events (extend them with `script: - id: !extend ev_minute`): `ev_minute` (every minute + when time/region/12-24h
  changes), `ev_region` (owner picked another city -> refetch your data).
- Settings: `id(region_sel).state` (index into `core/regions.h`; use `p4_region(...)` for name/lat/lon/prayer method),
  `id(clock_24h).state`. Helpers in `core/regions.h`: `p4_hm(h, m, h24)`, `P4_DAYS`, `P4_MONTHS`.
- The Settings app (`apps/settings.yaml`, `apps/settings_wifi.yaml`) holds Wi-Fi (+ up to 5 saved networks,
  tried automatically when the current one is gone), clock, region, screen (brightness, colour theme,
  wallpaper), updates. Keep it.
- Colour themes: `P4_THEMES` in `core/regions.h` (name, page gradient, accent). `apply_theme` (core/ui.yaml)
  restyles `st_page`, `st_accent` (main buttons: use `styles: st_accent`) and `st_card`.
- Wallpaper: `wallpapers/wallpaper1.jpg` (1280x800, any JPG/PNG; it is resized at build). Shown on home
  only, with a dark veil; Settings > Screen switches it off.
- Typing: any `textarea` + `keyboard`. `p4_keyboard_add_arabic(kb)` adds the Arabic layout (USER_1),
  `p4_keyboard_toggle_lang(kb)` switches it. LVGL stores shaped Arabic: run `p4_deshape()` on the text
  before saving/re-setting it (see `apps/notes.yaml`).
- Persisted values: `globals` with `restore_value: true`. Globals are declared BEFORE `core/regions.h`
  is included, so their type must be a builtin/std type (e.g. `std::array<char, 720>`), not a struct
  from the header.
- Clock: internet time (SNTP) is written into the RX8025T RTC chip on every sync and read back at boot,
  so the clock keeps going without internet (`core/device.yaml`).
- Sound (core/device.yaml, faked in `sim/stubs.yaml`): ES8311 -> `speaker_out`, fed by `audio_mixer`
  (rtttl `beeper` for the alarm tone + media_player `adhan_player` for MP3 URLs through a resampler).
  Scripts: `set_volume(level)` (global, `id(sound_volume)`), `alarm_sound_start(level)` / `alarm_sound_stop`,
  `adhan_play(voice)` / `adhan_stop`. Switch `speaker_amp` must be on while playing (the scripts do it).
  Adhan voices (name + MP3 URL) = `p4_adhans()` (data/panel.json, defaults in core/regions.h).
- **Live data, no firmware needed**: `data/panel.json` (cities, colour themes, adhan voices). The panel reads it
  every 3 minutes (script `data_fetch`, core/ui.yaml) and keeps the last copy for offline boots. To change
  those lists, edit ONLY that file. The tables in core/regions.h are the fallback defaults; always read the
  lists through `p4_regions()` / `p4_region(i)`, `p4_themes()` / `p4_theme(i)`, `p4_adhans()` / `p4_adhan(i)`.
  Apps that show them extend `ev_data`.
- Battery: `id(battery_charging)` is estimated from the voltage (no charge pin on this board), see core/battery.yaml.
- Lists of rows (alarms, notes) are fixed hidden rows `xxx_row_0..N-1` shown by a refresh script.

## Arabic text — read before writing labels
- Fonts `f_title` / `f_card_title` / `f_body` / `f_small` (IBM Plex Sans Arabic) contain the Arabic
  presentation forms LVGL needs. Do NOT switch to a font without them (Cairo, Tajawal, Almarai... show boxes).
- Mixing Arabic and numbers in one label: put the Arabic first ("العظمى 27°", "العصر 2:52"). A label that
  starts with a number followed by Arabic is fine too ("11 جمادى"). Labels are `base_dir: AUTO`.
- Don't set `base_dir: RTL` on containers whose children use `align:` + `x:` (RTL mirrors them).

## See your change before it ships (simulator)
`sim/sim.yaml` builds the same UI for a PC and saves a screenshot of every page:
```
sudo apt install libsdl2-dev ninja-build && pip install esphome==2026.11.1 pillow
esphome compile sim/sim.yaml
SDL_VIDEODRIVER=dummy sim/.esphome/build/p4-sim/.pioenvs/p4-sim/program
# -> sim/.esphome/snapshots/p4-sim/page_XX.bmp (+ wifi_*.bmp)
```
LOOK at the screenshots (overlaps, cut text, boxes instead of letters) before pushing. The
"Preview screenshots" GitHub action does the same on every push (artifact "screenshots").
If you add a device-only script (hardware action), add a fake with the same name to `sim/stubs.yaml`.

## What you may change freely
- `apps/` — every app, widget, page, colour, layout (ESPHome LVGL: https://esphome.io/components/lvgl/).
- `core/theme.yaml` — colours, fonts, icons (new icon = add its code point to `&mdi_glyphs`).
- `core/regions.h` — default cities/themes/adhans + helpers. `data/panel.json` — the live lists (no rebuild).
- `core/ui.yaml` — home layout, status bar, styles (keep `page_home` first and `page_updating`).
- `panel.yaml` substitutions: `friendly_name`, `update_check_interval`.

## What you must NOT change unless explicitly asked
- `hardware/`, `core/network.yaml`, `core/updates.yaml`, `core/device.yaml`, `apps/settings_wifi.yaml`,
  `components/`, `.github/workflows/`. These keep the panel online and updatable.
- Never add Wi-Fi passwords, API keys or tokens: this repo is public.

## Workflow
1. Edit. Validate: `esphome config panel.yaml` and run the simulator (above) and look at the screens.
2. Push to `main` (or open a PR first: PRs are compiled for the panel but not published).
   Watch "Build & publish firmware". If it fails, fix and push again — the panel keeps the last good version.
3. The panel shows "جاري التحديث..." with a progress bar, reboots, done.

## Hardware
See `docs/HARDWARE.md` (specs, pin map, battery/mic/speaker/camera, V1/V2/V3 variants, flashing) and `docs/hardware/`.
