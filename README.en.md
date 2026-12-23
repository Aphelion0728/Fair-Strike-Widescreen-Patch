<div align="center">

# Fair Strike Widescreen Patch + Control Fix

16:9 / 16:10 widescreen rendering for the Steam version, plus control bindings that survive a restart

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="release v1.2.0" src="https://img.shields.io/badge/release-v1.2.0-2ea44f?style=flat-square"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="Windows 10/11 x64" src="https://img.shields.io/badge/Windows-10%2F11%20x64-0078D4?style=flat-square&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="portable single EXE" src="https://img.shields.io/badge/portable-single%20EXE-f9a825?style=flat-square"></a>
<img alt="native Win32 UI" src="https://img.shields.io/badge/UI-native%20Win32-6f42c1?style=flat-square">
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/blob/main/LICENSE"><img alt="MIT license" src="https://img.shields.io/github/license/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=license"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/stargazers"><img alt="GitHub stars" src="https://img.shields.io/github/stars/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=stars&logo=github"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases"><img alt="release downloads" src="https://img.shields.io/github/downloads/Aphelion0728/Fair-Strike-Widescreen-Patch/total?style=flat-square&label=downloads&logo=github"></a>

[Download](#download) · [Interface](#interface) · [FAQ](#faq) · [中文](README.md)

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch_EN.exe"><img alt="Download English Windows x64" src="https://img.shields.io/badge/Download-English%20Windows%20x64-2ea44f?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch.exe"><img alt="Download 中文版 Windows x64" src="https://img.shields.io/badge/Download-中文版%20Windows%20x64-1f6feb?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="Download v1.2.0" src="https://img.shields.io/badge/Download-v1.2.0-181717?style=for-the-badge&logo=github&logoColor=white"></a>

</div>

---

**Fair Strike Widescreen Patch + Control Fix** is an unofficial single-file tool that does two things for the Steam version of *Fair Strike*: it enables 16:9 / 16:10 widescreen rendering, and it fixes the bug where control bindings revert to defaults after a restart. Select the game root directory and click Install once. The tool validates every original file individually, creates a separate backup for each, and can restore everything at any time. Two builds are published side by side — a Chinese UI and an English UI — with identical behaviour, validation logic, and file changes.

## Download

**Version 1.2** · Windows 10 / 11 x64 · No .NET, Python, or extra runtime required · Chinese / English UI

| Build | File | Description |
| :--- | :--- | :--- |
| **English UI** | [`FairStrikeWidePatch_EN.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch_EN.exe) | English title, labels, buttons, log, and message boxes; single file, just run it |
| **Chinese UI** | [`FairStrikeWidePatch.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch.exe) | Chinese interface; single file, just run it |
| **Release page** | [v1.2.0](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0) | Release notes and checksums |

- English build: 764,416 bytes · SHA256 `ECFD04E2129E10BFE80E3C3DE99B3824F28FF76FEE9B229736EDD1B937EC1305`
- Chinese build: 752,640 bytes · SHA256 `FE0B6DF57722BCE405BB971F45DF1447DEC758D77660216B996A530BBB6B58F9`
- Both builds use the same patched bytes, the same validation rules, and the same backup file names; use either one. A backup created by one build can be restored by the other.
- If Windows SmartScreen reports an unknown publisher, verify the SHA256, then choose "More info → Run anyway".

## Features

- Enables 16:9 and 16:10 widescreen rendering; 21:9 and 4:3 remain filtered.
- Fixes control persistence: bindings set in Settings > Controls and confirmed with Apply survive a restart.
- One click applies the widescreen patch and the control fix together; each file is validated and backed up separately and can be restored as a whole.
- Single portable exe with a standard Win32 interface and Per-Monitor V2 DPI support.
- Validates file size, SHA256, and key bytes before patching; only a confirmed original `Engine.dll` and two original scripts are modified.
- Automatically backs up to `Engine.dll.bak_16x9_16x10`, `GameSettings.script.bak_16x9_16x10`, and `Common\SettingsMenu.script.bak_16x9_16x10`.
- Writes through a temporary file with atomic replacement, then verifies SHA256 again; a failed script write is rolled back.
- After install or restore, script timestamps are pushed past the compiled cache so the engine recompiles; the `Cache` folder is never deleted (deleting it crashes the game with a stack overflow).
- Stops without touching any file if `FS.exe` is running or a file is locked.

## Interface

The tool uses a fixed-size 4:3 window that cannot be resized: the game cover is on the left, the game directory selector and run log are on the right, and "Restore Original / Install Patch" buttons are at the bottom right. The log lists the current state of `Engine.dll` and both scripts, backup verification results, and SHA256 values.

`FairStrikeWidePatch_EN.exe` keeps the same layout, coordinates, cover art, and DPI behaviour; only the title, labels, buttons, log lines, and message boxes are English. Its validation and write logic maps line for line to the Chinese build, including the order in which failure conditions are evaluated.

## 1.2 Highlights

- Bundles the control-persistence fix: `GameSettings.script` and `Common\SettingsMenu.script` are replaced so Apply saves bindings to `FSB_*` values under `HKCU\Software\G5 Software\Fair Strike` and startup reads them back.
- A single click applies both the widescreen patch and the control fix; each file is validated and backed up separately, and both can be restored together.
- Mixed states are detected correctly: widescreen only, control fix only, both installed, the legacy 16:9 patch, and unknown files are never misjudged or rewritten.
- After writing a script its timestamp is pushed past `Cache\*script.cache` so the engine recompiles; the same applies when restoring, and the cache is never deleted.
- Uninstall removes the `FSB_*` values written by the control fix and reports how many were removed.
- Both scripts ship as embedded resources and are verified by SHA256 at startup, so a corrupted build can never write into the game folder.

## 1.1 Highlights

- Added a fully English build, `FairStrikeWidePatch_EN.exe`, released alongside the Chinese build with the same patched bytes and validation rules.
- English log messages, error texts, and result dialogs; the Chinese build keeps its original wording and behaviour unchanged.
- Both builds recognise and restore the backup created by the other (`Engine.dll.bak_16x9_16x10`).
- The build script accepts `-Lang all|zh|en` to produce either or both exes.

## 1.0 Highlights

- First public release: 16:9 / 16:10 widescreen patch as a single exe.
- Original-file SHA256 and byte validation, automatic backup, atomic write, and post-write verification.
- Restore support; rebuilds the original from a known patched version when no backup exists.
- Game-running and file-lock detection; standard Win32 interface with Per-Monitor V2 DPI.

## Supported Resolutions

| Aspect ratio | Examples | Status |
| :--- | :--- | :--- |
| 16:9 | 1920×1080, 2560×1440, 3840×2160 | Supported |
| 16:10 | 1920×1200, 2560×1600 | Supported |
| 21:9 | 2560×1080, 3440×1440 | Not supported; still filtered |
| 4:3 | 1024×768, 1600×1200 | Not supported; still filtered |

## Install and Restore

### Install

1. Fully exit the game and make sure no `FS.exe` process remains in Task Manager.
2. Run `FairStrikeWidePatch_EN.exe` (English UI) or `FairStrikeWidePatch.exe` (Chinese UI).
3. Select the game root directory (containing `FS.exe`, `Engine.dll`, and both `.script` files).
4. Click "Install Patch" and wait for the success message. The widescreen patch and the control fix are applied together.

### Restore

1. Fully exit the game.
2. Open the tool, select the same directory, and click "Restore Original".
3. Each backup is used first; if a backup is missing but the file is a known patched version, it is rebuilt from the embedded original.
4. The `FSB_*` values written by the control fix are removed as well.

### Using the control fix

1. Launch the game, open Settings > Controls, and change your bindings.
2. Click **Apply** (the only place the game commits bindings).
3. Exit and start the game again; the bindings are restored from the registry. Changes that are never confirmed with Apply are not saved.

## Validation and Backup

- Validates `Engine.dll` size (2,457,600 bytes), SHA256, and key bytes at specific offsets.
- Both scripts are classified as original, fixed, or unknown by SHA256; unknown versions, missing files, and invalid backups are rejected.
- Creates a `.bak_16x9_16x10` backup next to each file: `Engine.dll`, `GameSettings.script`, and `Common\SettingsMenu.script`.
- Writes through a temporary file with atomic replacement, then verifies SHA256 again; a failed script write is rolled back to the original.
- After writing a script, its timestamp is set past `Cache\GameSettingsscript.cache` / `Cache\CommonSettingsMenuscript.cache` so the engine recompiles; the cache files themselves are left untouched.
- Core change: 21 bytes are replaced starting at `Engine.dll` offset `0x2B8B5`, and the constant at `0x1CA068` is restored to `0.75`.

Original / patched SHA256:

| File | Original | Patched |
| :--- | :--- | :--- |
| `Engine.dll` | `1712EEB509A1C6E7487D226447AFA611E1668C230A90B3255ACDFBC8ED0C87B1` | `F060231968917110D51121579DDF114FB5C1B9BDB24C7D69E3378A552995BF16` |
| `GameSettings.script` | `EB68EF79A5B0E25F9D76B743F5CE6FEC0843C54AFE01C98EB3407E436565E91F` | `2796C38324FFCA662E1249C52FC9289D67B8E15D2533A90310C8911FDBEF8AEF` |
| `Common\SettingsMenu.script` | `DFB94A6DE4C8FA3D9918286148D43E5DCAAE1243012EC266D4FF8BEFF813AE2D` | `A3E58C0FB015A9A2352468542A89F9015952A60EC5DFA9633253411DE8051F50` |

## FAQ

**The tool says the game is running and refuses to install.**  
Fully exit the game and end all `FS.exe` processes in Task Manager. When the game is running or the file is locked, the tool leaves every file untouched.

**Can I use 21:9 or 4:3?**  
No. The patch only allows 16:9 and 16:10; 21:9 and 4:3 remain filtered by the game.

**Where is the backup?**  
In the game directory: `Engine.dll.bak_16x9_16x10`, `GameSettings.script.bak_16x9_16x10`, and `Common\SettingsMenu.script.bak_16x9_16x10`. Do not delete them; they are used for restoring.

**Can I restore if the backup is lost?**  
If the current file is a known patched version, the tool can rebuild the original from the embedded copy. Otherwise, use Steam's "Verify integrity of game files" or reinstall the game.

**The bindings still do not persist.**  
You must click **Apply** in Settings > Controls; that is the only place the game commits bindings. Also note that Steam's "Verify integrity of game files" overwrites the patched scripts, so the fix must be installed again.

**Why not just delete the script cache?**  
Deleting `Cache\GameSettingsscript.cache` makes the game crash with a stack overflow on startup. The tool only moves the script timestamps past the cache so the engine recompiles, and never touches the cache files.

**Does it modify other files?**  
Only `Engine.dll` and the two scripts `GameSettings.script` and `Common\SettingsMenu.script`. Restoring also removes the `FSB_*` registry values written by this tool.

**Does it require administrator rights?**  
Usually not. If the game directory is protected and writing fails, run the tool as administrator.

**Which game versions are supported?**  
Only a Steam original `Engine.dll` and the two original scripts that pass validation. Unknown versions or the old patch are rejected, and the tool will not force a change.

## Build From Source

Requires 64-bit MinGW-w64 (`g++`, `windres`) and PowerShell.

```powershell
# Chinese + English builds
powershell -ExecutionPolicy Bypass -File build\build.ps1
# One build only
powershell -ExecutionPolicy Bypass -File build\build.ps1 -Lang zh
powershell -ExecutionPolicy Bypass -File build\build.ps1 -Lang en
```

Output: `dist\FairStrikeWidePatch.exe` (Chinese UI) and `dist\FairStrikeWidePatch_EN.exe` (English UI).

For copyright reasons, the repository does not include the game cover `src/assets/cover.jpg`, the icon extracted from the game `src/assets/app.ico`, or the script blobs used by the control fix under `src/assets/keyfix/` (`GameSettings.script.orig/.patched`, `SettingsMenu.script.orig/.patched`). Place your own copies there before building, otherwise resource compilation will fail.

## Credits and License

- Unofficial patch; not affiliated with the game's developer or publisher.
- Thanks to the community for sharing widescreen patch ideas.
- Licensed under the MIT License; see [LICENSE](LICENSE).
- The repository contains only the tool source, build script, and compiled binary. It does not contain game binaries such as `Engine.dll` or `FS.exe`, nor game assets.
