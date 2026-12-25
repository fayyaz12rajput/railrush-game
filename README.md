# RailRush 🚆🏃

Original three-lane endless-runner Android game. Dodge moving trains, jump barriers,
slide under beams, collect coins and power-ups across **200 levels**.

**Package:** `com.railrush.game` · **Version:** 2.0 (versionCode 3) · **Min Android:** 7.0 (API 24) · **Target:** API 35

## Features

- **200 playable levels** — level-select grid, sequential unlock, target distance + target
  coins per level, 1–3 star rating, coin rewards, 8 visual themes (new theme every 25 levels),
  difficulty progression (speed, obstacle density, moving-train frequency all scale with level)
- **5 playable characters** (Ayaan, Maya, Zayn, Nova, Rio) — original OBJ models with
  procedural limb animation (run / jump / slide / idle), coin unlocks and 5-step upgrades
  (longer power-up duration)
- **Moving trains** (oncoming, speed grows with level), vans, barriers, crates, barrels,
  service carts, fences, cones, overhead beams — from the original 3D asset pack
- **Power-ups:** 🧲 Magnet, 🚀 Jetpack, 🛡 Shield, 👟 Super Jump
- **Missions & rewards** — 10 lifetime missions with claimable coin rewards
- **Menus:** main menu, level select, missions, settings (sound / music / vibration /
  graphics quality / reset), pause, level-complete and game-over screens
- **Save system** — progress, wallet, stars, unlocks, upgrades, mission stats and settings
  persist on-device (localStorage)
- **Sound** — WebAudio-generated SFX (coin, jump, slide, power-up, crash, win) + background
  music loop, no audio files needed
- **Controls:** swipe ◀ ▶ lane, ▲ jump, ▼ slide (keyboard arrows / space also work)
- Fully offline, ~300 KB APK

## Repository layout

```
app/                     Android app (WebView shell + game)
  AndroidManifest.xml
  src/com/railrush/game/MainActivity.java
  assets/index.html      Game UI + logic (Three.js)
  assets/chars.js        5 character models (OBJ converted)
  assets/assets.js       27 asset-pack models (OBJ converted)
  assets/three.min.js    Three.js
characters/              Original character OBJ + MTL files
assetpack/               Original 3D asset pack (trains, obstacles, power-ups, props)
rigging/                 Blender auto-rig script + instructions
RailRush_UE5_Starter/    Unreal Engine 5 C++ starter project (alternative engine path)
build.sh                 One-command Android APK + AAB build
signing/                 Release keystore (PRIVATE — never commit/share; gitignored)
```

## Build the Android APK + AAB

Requirements: JDK 17, Android build-tools (aapt2, d8, zipalign, apksigner),
`android.jar` (API 35), and bundletool for the AAB. No Gradle needed.

```bash
./build.sh
```

This compiles the Java shell, dexes it, packages assets, aligns and signs
`RailRush-v2.0.apk`, then builds and signs `RailRush-v2.0.aab` (Play Store bundle)
with the same release keystore in `signing/`. Adjust the tool paths at the top of
`build.sh` for your machine. **Keep the keystore and its password private and backed
up** — every future update must be signed with the same key.

Install for testing:

```bash
adb install -r RailRush-v2.0.apk
```

## Unreal Engine 5 project

`RailRush_UE5_Starter/` contains the original UE5 C++ starter (three-lane runner,
swipe controls, track spawning, coins/obstacles) for a native-engine version.
Open `RailRush.uproject` in Unreal Engine 5.4+, generate project files, and follow
its README for level/Blueprint setup and Android packaging. The shipped Android
build above uses the lightweight Three.js version so it runs on low-end phones.

## Gameplay notes

- A level is complete when you reach the target distance **and** collect the target
  coins; extra coins earn more stars.
- Coins bank into your wallet even on a crash — spend them on characters and upgrades.
- Shield saves you from one crash. Jetpack flies over everything and spawns a coin line.
