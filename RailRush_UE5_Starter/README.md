# RailRush – Unreal Engine 5 Android Starter

An original three-lane endless-runner starter project written in Unreal Engine C++.

## Included in this source package

- Automatic forward running
- Three-lane movement and interpolation
- Jump and slide actions
- Touch swipe controls (left/right/up/down)
- Third-person spring-arm camera
- Runtime track segment spawning and cleanup
- Configurable obstacle and coin actor classes
- Coin collection and score tracking
- Temporary speed boost API
- Optional UMG widget class hook
- Basic Android project configuration starting point

## Important scope note

This is a **playable gameplay foundation**, not a finished commercial game. It intentionally uses Unreal's basic cube/cylinder meshes as placeholders. A production release still needs authored character/train/track assets, animation state machine, obstacle patterns, power-up actors, menus, audio, save data, performance tuning, QA and store compliance.

## Requirements

- Unreal Engine 5.4 (or migrate the project to your installed UE5 version)
- Visual Studio 2022 with Desktop development with C++, Game development with C++, and the Unreal workload
- Android Studio / Android SDK and NDK versions supported by your exact Unreal Engine version
- A supported JDK configured through Unreal's Android settings

## Open and compile

1. Extract the ZIP.
2. Right-click `RailRush.uproject` and choose **Generate Visual Studio project files**.
3. Open `RailRush.sln` in Visual Studio.
4. Select `Development Editor` and your host platform, then build.
5. Open `RailRush.uproject` in Unreal Editor.

If Unreal reports a missing target or stale project files, close the editor, regenerate project files, and rebuild.

## Required editor setup

1. Create a level named `L_Runner`.
2. Add an instance of `TrackManager` to the level.
3. Create Blueprint child classes:
   - `BP_RunnerObstacle` from `RunnerObstacle`
   - `BP_RunnerCoin` from `RunnerCoin`
4. Assign those Blueprint classes to `ObstacleClass` and `CoinClass` on the TrackManager instance.
5. Set the level's GameMode to `RunnerGameMode` (already configured as the global default).
6. Create a Widget Blueprint derived from `UserWidget`, design the HUD, and assign it to `HUDWidgetClass` on a Blueprint child of `RunnerGameMode`.
7. Set the level as the Editor startup map and Game Default Map in Project Settings.

The runner currently spawns at the world origin. The floor segments are generated around X=0 and the track manager expects the runner to move along positive X.

## Controls

| Action | Keyboard | Touch |
|---|---|---|
| Move left | A / Left Arrow | Swipe left |
| Move right | D / Right Arrow | Swipe right |
| Jump | Space | Swipe up |
| Slide | Left Ctrl | Swipe down |

Touch input is implemented through legacy touch bindings. Verify touch input on a real Android device and adapt it to Enhanced Input if your project uses that system.

## Android build

1. Install Android Studio and the SDK/NDK/JDK versions specified in Epic's documentation for your Unreal Engine version.
2. In Unreal Editor, open **Edit → Project Settings → Platforms → Android**.
3. Configure SDK, NDK and JDK paths using the Android setup wizard or documented paths.
4. Set package name to a unique reverse-domain identifier, e.g. `com.yourstudio.railrush`.
5. Set orientation to Portrait.
6. Set minimum SDK and target SDK to values accepted by your installed Unreal version and current Google Play requirements.
7. Configure signing credentials for release builds. Keep keystore files and passwords private.
8. Select **Platforms → Android → Package Project → Android (ASTC)** for a modern device build, or ETC2 for broader compatibility.
9. Test the generated APK on physical devices before producing a signed AAB for Play Console.

Android toolchain requirements change. Follow the Android requirements page for your exact Unreal Engine release rather than copying SDK/NDK numbers from an older tutorial.

## Asset production specifications

### Player
- One original humanoid character, approximately 175–185 cm tall
- Skeletal mesh, clean topology, mobile-friendly materials
- LOD0 target: 35k–55k triangles; LOD1: 18k–28k; LOD2: 8k–14k
- 2K textures for hero character where practical; 1K for secondary assets
- Animations: idle, run, jump start/loop/land, slide, hit, celebrate

### Railway environment
- Modular track segment: 20 m long, 6–9 m playable width
- Separate rail, sleeper, ballast, platform and trim meshes
- Reusable modular tunnel, station, bridge and city facade kits
- 1K–2K texture sets; use trim sheets and material instances
- Bake lighting where possible; limit dynamic shadow casters

### Trains and obstacles
- Train cars modularized into front/middle/rear sections
- Collision meshes simplified independently from visual meshes
- Distinct obstacle silhouettes for jump, slide and lane-dodge decisions
- Avoid expensive transparent materials and excessive material slots

### Mobile rendering targets
- Start with 30 FPS minimum on mid-range Android; target 60 FPS on capable devices
- Use LODs, texture streaming, instanced meshes, pooled actors and conservative particle counts
- Profile on actual devices; do not rely only on editor FPS
- Consider Forward Shading and mobile-appropriate lighting/material features

## Gameplay systems still required for production

- Animation Blueprint and animation notifies
- Pattern-based obstacle generation and fair difficulty validation
- Train movement and collision patterns
- Magnet and jetpack power-up actors
- Hoverboard / temporary-hit protection
- Missions, daily rewards, character unlocks and shop
- Persistent best score and currency using SaveGame
- Pause, settings, game-over and restart menus
- Audio manager, music and SFX
- Haptics and accessibility settings
- Analytics, privacy disclosures and store compliance

## QA checklist

- [ ] Left/right lane changes never leave the three-lane track
- [ ] Swipe detection works across common Android aspect ratios
- [ ] Jump and slide cannot create stuck capsule states
- [ ] Obstacles reliably end the run
- [ ] Coins increment once and disappear after collection
- [ ] Track generation never leaves a visible gap
- [ ] Long runs do not cause unbounded actor growth
- [ ] Pause and resume behave correctly
- [ ] Test low-memory and thermally throttled devices
- [ ] Test Android back button and lifecycle interruptions
- [ ] Verify signed release package on multiple physical devices

## Known limitations in this starter

- The default obstacle and coin classes are primitive placeholders.
- Track generation currently places a simple floor and one obstacle/coin lane per segment; it is not yet a complete authored pattern system.
- The game-over state pauses the world but does not yet show a restart screen.
- The HUD hook creates a Widget Blueprint if assigned, but the actual HUD layout and data binding must be authored.
- Boost API is present; magnet, jetpack and hoverboard systems are not implemented in this starter.
- This package has not been compiled against your local Unreal installation. Build and resolve any version-specific compiler/toolchain differences before production use.
