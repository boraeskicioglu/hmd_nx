# How Many Dudes? Android Port for Nintendo Switch

This is a wrapper/port of the Android version of **How Many Dudes?** (`com.bscotch.hmd`, build `100.0.890`) for the Nintendo Switch.

The original Android ARM64 GameMaker runner (`libyoyo.so`) is loaded and executed natively inside a lightweight Android/JNI compatibility layer. The wrapper provides the platform services required by the game, including graphics, audio, video playback, touch input, saving, and suspend/resume support.

No original game code or assets are included in this repository.

## How to Install

You need a legally obtained Android APK of **How Many Dudes?**, specifically the ARM64 build `100.0.890`. The official game is available from [Google Play](https://play.google.com/store/apps/details?id=com.bscotch.hmd).

From the APK, you need:

- `lib/arm64-v8a/libyoyo.so` — the GameMaker runner.
- The entire `assets/` folder — including `game.droid`, audio, fonts, localization files, and all other game data.
- The APK itself, renamed to `game.apk`.

### Automatic setup on Windows

Place your legally obtained APK somewhere on your computer, then run the included PowerShell helper from the project directory:

```powershell
.\tools\prepare_game.ps1 C:\path\to\how-many-dudes.apk
```

The script verifies the required ARM64 runner and game data, then creates a ready-to-copy folder at `sd_card/hmd_nx/`.

### Manual setup

1. Create `hmd_nx` inside the `switch` folder on your SD card: `sdmc:/switch/hmd_nx/`.
2. Copy `hmd_nx.nro` into that folder.
3. Extract `lib/arm64-v8a/libyoyo.so` from your APK and place it beside the NRO.
4. Extract the complete APK `assets/` folder into `sdmc:/switch/hmd_nx/assets/`.
5. Copy the original APK beside the NRO and rename it to `game.apk`.

Your final layout should look like this:

```text
sdmc:/switch/hmd_nx/
├── hmd_nx.nro
├── libyoyo.so
├── game.apk
└── assets/
    ├── game.droid
    ├── options.ini
    ├── localization/
    ├── fonts/
    └── ...
```

Launch the Homebrew Menu using a game/title override by holding **R** while opening an installed game, then start `hmd_nx`.

## Controls

**How Many Dudes? is played entirely with the Nintendo Switch touch screen.** The original mobile interface is designed around tapping, dragging, and direct placement, so touch input is the natural control scheme for this port.

- Play in handheld mode with the touch screen.
- Joy-Con and Pro Controller input are not implemented.
- Docked output may render, but the game is not practically playable without access to the touch screen.

## Notes

- Applet/Album mode is not supported. Full title override is required for the memory and system access used by the Android loader.
- Gameplay, ASTC texture rendering, audio, cutscenes, saving, suspend/resume, and high-unit-count battles are supported.
- The wrapper enables the Switch performance profile while the game is in the foreground and releases it when suspended or closed.
- Save data, preferences, `config.txt`, and `debug.log` are stored in `sdmc:/switch/hmd_nx/`.
- Android-only services such as Google Play Games, cloud saves, achievements, billing, ads, and in-app updates are not available.
- This port targets build `100.0.890`. Other game versions may use a different GameMaker runner or import surface and are not guaranteed to work.

## Configuration

`config.txt` is created automatically on first launch and supports:

- `screen_width` / `screen_height` — render resolution. Leave both at `-1` for automatic sizing: 1280×720 in handheld mode and 1920×1080 in docked mode.
- `language` — Android language code reported to the game. The default is `en`.

## Crash Diagnostics

Every launch creates a fresh `debug.log` beside the NRO. If the game crashes, copy this file before launching it again and include it with the Atmosphère crash report.

The log records loader progress, module/import state, graphics and audio initialization, and periodic frame-time measurements without continuously writing high-volume per-frame messages.

## How to Build

You need the `devkitA64` toolchain and the following devkitPro packages:

- `switch-dev`
- `switch-sdl2`
- `switch-mesa`
- `switch-libdrm_nouveau`
- `switch-freetype`
- `switch-libpng`
- `switch-ffmpeg`

Run:

```sh
make
```

The resulting file is `hmd_nx.nro`.

## Credits

- [Bora Eskicioğlu](https://github.com/boraeskicioglu) / BESK Entertainment — Nintendo Switch wrapper and compatibility work.
- [Butterscotch Shenanigans](https://www.bscotch.net/) — creators of **How Many Dudes?**
- [fgsfdsfgs](https://github.com/fgsfdsfgs) for [max_nx](https://github.com/fgsfdsfgs/max_nx) and [NaGaa95](https://github.com/NaGaa95) for [ct_nx](https://github.com/NaGaa95/ct_nx), on which the loader architecture is based.
- [TheOfficialFloW](https://github.com/TheOfficialFloW) for the original PlayStation Vita Android `.so` loading work that pioneered this approach.
- The [Sonic Triple Trouble 16-bit Switch wrapper](https://github.com/boraeskicioglu/stt16bit_nx), which served as the starting point for this port.

## Legal

This is an unofficial fan-made compatibility wrapper and is not affiliated with or endorsed by Butterscotch Shenanigans, Nintendo, Google, or YoYo Games.

**How Many Dudes?** and all original game code, artwork, audio, names, and assets belong to Butterscotch Shenanigans and their respective rightsholders. Nintendo Switch is a trademark of Nintendo. GameMaker is a trademark of YoYo Games.

No APK, `libyoyo.so`, `game.droid`, or other copyrighted game asset is distributed by this repository. Users must obtain the original game legally from its official source. Piracy is not supported or condoned.

Unless otherwise stated, the source code in this repository is licensed under the MIT License. See [LICENSE](LICENSE) for details.
