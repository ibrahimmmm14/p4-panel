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
| `panel.yaml` | entry point, settings (timezone, name, update interval) | settings only |
| `dashboard/pages.yaml` | the screens: launcher, apps, widgets | **yes** |
| `dashboard/data.yaml` | internet data (weather, etc.) | **yes** |
| `core/theme.yaml` | colours, fonts, icons | yes |
| `core/network.yaml` | Wi-Fi hotspot setup, web page, time | rarely |
| `core/wifi_ui.yaml` | on-panel Wi-Fi page: scan, password, Arabic/English keyboard | no |
| `core/updates.yaml` | GitHub auto-update | no |
| `hardware/` | display/touch/Wi-Fi for V1/V2/V3 boards | no |
| `docs/HARDWARE.md` | full hardware reference: specs, pin map, variants, flashing, schematics | reference |
| `core/battery.yaml` | battery % in the status bar (GPIO52 ADC) | no |
| `docs/HARDWARE.md` | full hardware reference: specs, pin map, variants, flashing, schematics | reference |
| `components/gsl3680` | touch driver (from kvj/esphome via espcontrol, ESPHome licence) | no |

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
