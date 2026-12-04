# GlowDeer

Animated eyes and a glowing nose for a 3D-printed reindeer: two round GC9A01 screens (240×240) behind thermoformed domes, one WS2812B LED in the nose, an ESP32 in the head, and a phone web app over the reindeer's own WiFi hotspot. No app to install, no cloud.

*Français plus bas.*

## Features

- **Realistic eyes**: textured iris sliding over a fixed eye-white, cornea highlights, rounded eyelids, saccades and micro-saccades, breathing pupil, single and double blinks, wink. Two other styles: glossy dark eye and cartoon.
- **8 iris colours** (brown, hazel, green, blue, grey, violet, pink, gold) plus any custom colour.
- **Glowing nose**: colour, brightness, effects (steady, pulse, blink, flicker, rainbow).
- **GlowDeer web app** (FR/EN): join the `GlowDeer` WiFi, the page opens by itself (captive portal, or http://192.168.4.1).
- **Animation settings**: gaze liveliness and range, blink rate, pupil size.
- **Schedule**: up to 4 time slots with week days and time zone. Time comes from the internet (home WiFi) or from the phone. Between slots, the reindeer deep-sleeps when nothing can reach it.
- **Home Assistant**: home WiFi and MQTT are set in the app; MQTT discovery creates lights, buttons, selects, numbers, a schedule switch and a firmware update entity.
- **Online updates** from this repository's GitHub releases (app or Home Assistant), or upload a `.bin` from the browser.
- Optional AM312 motion sensor (sleep and wake-up) and battery measurement (low-battery shutdown).

## Boards

| PlatformIO env | Board | Notes |
|---|---|---|
| `xiao_c3` | Seeed XIAO ESP32-C3 | built-in LiPo charger (~380 mA), 18650 on the BAT pads |
| `supermini` | ESP32-S3 Super Mini or any ESP32-S3 | fastest, needs a TP4056 charger module |
| `esp32` | classic ESP32 DevKit (WROOM) | frame drawn in bands (less RAM), needs a TP4056 |
| `xiao_s3` | Seeed XIAO ESP32-S3 | built-in charger too slow for an 18650 |

Pins, screen rotation, mirroring and hotspot name/password are in [`src/config.h`](src/config.h). Change `PA_MDP` (hotspot password) before you build.

## Build and flash

```
pip install platformio
pio run -e xiao_c3 -t upload
```

Or flash the `glowdeer-<board>-complete.bin` file of a [release](../../releases/latest) at address `0x0` with esptool or an ESP web flasher.

On first power-up each screen shows a green arrow and the letter G (left) or D (right): adjust `ROTATION_G/D`, `SENS_G/D` and `PIN_CS_G/D` if needed.

## Releases

Each release holds `glowdeer.json` (version and notes, checked once a day by the reindeers) and one `glowdeer-<board>.bin` per board for online updates.

## Credits

Designed for the *Rentier 75cm NoAMS* reindeer by O.HA 3D on MakerWorld. The reindeer model itself is **not** part of this repository: get it from its author and respect its licence. Firmware by 3DPrint My Idea.

---

## En français

Yeux animés et nez lumineux pour un renne imprimé en 3D : deux écrans ronds GC9A01 derrière des dômes thermoformés, une LED WS2812B dans le nez, un ESP32 dans la tête, et une appli web sur le téléphone par le WiFi du renne (« GlowDeer »). Rien à installer, aucun cloud.

L'appli règle les yeux (8 teintes ou couleur libre, style, animation), le nez, la programmation horaire, le WiFi maison et Home Assistant (MQTT, découverte automatique), et installe les mises à jour publiées ici. Cartes : XIAO ESP32-C3 (chargeur intégré), ESP32-S3, ESP32 classique. Réglages de câblage dans `src/config.h`.

## License

MIT, see [LICENSE](LICENSE).
