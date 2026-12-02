# Instructions for Claude (or any AI) editing this repo

This repo IS the software of a physical 10.1" touch panel (Guition JC8012P4A1, ESP32-P4,
1280x800 landscape). Every push to `main` is built by GitHub Actions and the panel installs
it over Wi-Fi by itself within ~5 minutes of the build finishing (it reboots once).
Nobody can plug in a USB cable, so a broken build is harmless but a firmware that
boots and then can't reach Wi-Fi is NOT. Be careful.

## What you may change freely
- `dashboard/pages.yaml` — every screen, tile, label, colour, layout (ESPHome LVGL syntax:
  https://esphome.io/components/lvgl/). Keep `page_home` as the first page and keep `page_updating`.
- `dashboard/data.yaml` — scripts/intervals that fetch internet data with `http_request`
  and push it into labels.
- `core/theme.yaml` — colours and fonts. Any new icon must be added to the `glyphs` list
  of the icon font (Material Design Icons code points, e.g. "\U000F0599").
  Any new Arabic/English text works with `f_body` / `f_title`.
- `panel.yaml` substitutions: `timezone`, `friendly_name`, `update_check_interval`.

## What you must NOT change unless explicitly asked
- `hardware/` (display/touch/Wi-Fi pins), `core/network.yaml`, `core/updates.yaml`, `core/wifi_ui.yaml` (on-panel Wi-Fi page + keyboard),
  `components/`, `.github/workflows/`. These keep the panel online and updatable.
- Never add Wi-Fi passwords, API keys or tokens: this repo is public.

## Workflow
1. Edit, then validate locally if you can: `pip install esphome==2026.11.1 && esphome config panel.yaml`.
2. Push to `main`. Watch the "Build & publish firmware" action. If it fails, fix and push again —
   the panel keeps running the last good version.
3. The panel shows "جاري التحديث من GitHub..." with a progress bar, reboots, done.

## Hardware
See `docs/HARDWARE.md` (specs, pin map, battery/mic/speaker/camera, V1/V2/V3 variants, flashing) and `docs/hardware/` (schematics, drawings).

## Screen map
- Layout: "smart display" (Nest Hub style), Arabic/RTL. Top 56px status bar on every page (`top_layer`).
- Home: giant clock + Gregorian/Hijri date on the right, 3 info cards on the left (weather, next prayer, note), app dock at the bottom (6 colored icons). City, notes, prayer method = substitutions in `dashboard/data.yaml`.
- Each app page has a back button at top-left (x 24, y 70) and a centered title. Pages use style `st_page` (gradient background).
