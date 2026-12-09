# GlowEyes

![GlowEyes](docs/banniere.png)

Animated eyes for 3D-printed creatures (a reindeer, an Easter bunny, more to come): two round GC9A01 screens (240×240) behind thermoformed domes, an optional WS2812B LED in the nose, an ESP32 in the head, and a phone web app over the creature's own WiFi hotspot. No app to install, no cloud.

*Français plus bas.*

## Features

- **Three eye styles**: realistic (textured iris, cornea highlights, rounded eyelids), manga (big glossy iris) and chibi (dark sparkly eyes). Happy « ^ ^ » eyes and a heart on the wink in the manga and chibi styles.
- **Creatures**: side eyes (reindeer, mirrored gaze towards the nose) or front eyes (bunny, both eyes look the same way). Name and creature are set in the app.
- **Lifelike gaze**: saccades and micro-saccades, breathing pupil, single and double blinks, three moods (calm, normal, lively).
- **8 iris colours** (brown, hazel, green, blue, grey, violet, pink, gold) plus any custom colour.
- **Glowing nose**: colour, brightness, effects (steady, pulse, blink, flicker, rainbow).
- **GlowEyes web app** (FR/EN): join the `GlowEyes` WiFi, the page opens by itself (captive portal, or http://192.168.4.1).
- **Schedule**: up to 4 time slots with week days and time zone. Time comes from the internet (home WiFi) or from the phone. Between slots, the creature deep-sleeps when nothing can reach it.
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

Or flash the `…-<board>-complete.bin` file of a [release](../../releases/latest) at address `0x0` with esptool or an ESP web flasher.

On first power-up each screen shows a green arrow and the letter G (left) or D (right): adjust `ROTATION_G/D`, `SENS_G/D` and `PIN_CS_G/D` if needed.

## Releases

Each release holds `gloweyes.json` (version and notes, checked once a day by each creature) and one `gloweyes-<board>.bin` per board for online updates.

## Credits

Designed for the *Rentier 75cm NoAMS* reindeer by O.HA 3D on MakerWorld. The reindeer model itself is **not** part of this repository: get it from its author and respect its licence. Firmware by 3DPrint My Idea.

---

## En français

Yeux animés pour créatures imprimées en 3D (un renne, un lapin de Pâques, d'autres à venir) : deux écrans ronds GC9A01 derrière des dômes thermoformés, une LED WS2812B facultative dans le nez, un ESP32 dans la tête, et une appli web sur le téléphone par le WiFi de la créature (« GlowEyes »). Rien à installer, aucun cloud.

L'appli règle la créature et son nom, les yeux (8 teintes ou couleur libre, style réaliste, manga ou chibi, caractère du regard), le nez, la programmation horaire, le WiFi maison et Home Assistant (MQTT, découverte automatique), et installe les mises à jour publiées ici. Cartes : XIAO ESP32-C3 (chargeur intégré), ESP32-S3, ESP32 classique. Réglages de câblage dans `src/config.h`.

## License

MIT, see [LICENSE](LICENSE).
