<div align="center">

# Fair Strike Widescreen Patch

16:9 / 16:10 widescreen rendering for the Steam version

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="release v1.1.0" src="https://img.shields.io/badge/release-v1.1.0-2ea44f?style=flat-square"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="Windows 10/11 x64" src="https://img.shields.io/badge/Windows-10%2F11%20x64-0078D4?style=flat-square&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="portable single EXE" src="https://img.shields.io/badge/portable-single%20EXE-f9a825?style=flat-square"></a>
<img alt="native Win32 UI" src="https://img.shields.io/badge/UI-native%20Win32-6f42c1?style=flat-square">
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/blob/main/LICENSE"><img alt="MIT license" src="https://img.shields.io/github/license/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=license"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/stargazers"><img alt="GitHub stars" src="https://img.shields.io/github/stars/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=stars&logo=github"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases"><img alt="release downloads" src="https://img.shields.io/github/downloads/Aphelion0728/Fair-Strike-Widescreen-Patch/total?style=flat-square&label=downloads&logo=github"></a>

[Download](#download) · [Interface](#interface) · [FAQ](#faq) · [中文](README.md)

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch_EN.exe"><img alt="Download English Windows x64" src="https://img.shields.io/badge/Download-English%20Windows%20x64-2ea44f?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch.exe"><img alt="Download 中文版 Windows x64" src="https://img.shields.io/badge/Download-中文版%20Windows%20x64-1f6feb?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="Download v1.1.0" src="https://img.shields.io/badge/Download-v1.1.0-181717?style=for-the-badge&logo=github&logoColor=white"></a>

</div>

---

**Fair Strike Widescreen Patch** is an unofficial single-file tool that enables 16:9 / 16:10 widescreen rendering for the Steam version of *Fair Strike*. Select the game root directory and click Install. The tool validates the original file, creates a backup before modifying anything, and can restore the original at any time. Two builds are published side by side — a Chinese UI and an English UI — with identical behaviour, validation logic, and file changes.

## Download

**Version 1.1** · Windows 10 / 11 x64 · No .NET, Python, or extra runtime required · Chinese / English UI

| Build | File | Description |
| :--- | :--- | :--- |
| **English UI** | [`FairStrikeWidePatch_EN.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch_EN.exe) | English title, labels, buttons, log, and message boxes; single file, just run it |
| **Chinese UI** | [`FairStrikeWidePatch.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch.exe) | Chinese interface; single file, just run it |
| **Release page** | [v1.1.0](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0) | Release notes and checksums |

- English build: 695,808 bytes · SHA256 `242F2930EA3ED207AEE8463E6BFBD0B98EF5D9EC5ADD7B8C4D7818B2A2094779`
- Chinese build: 687,616 bytes · SHA256 `EC5074796F348AC865E537FCB2FE82E82DA3704A727A95D6D4BC9CEAC10467AB`
- Both builds use the same patched bytes, the same validation rules, and the same backup file name; use either one. A backup created by one build can be restored by the other.
- If Windows SmartScreen reports an unknown publisher, verify the SHA256, then choose "More info → Run anyway".

## Features

- Enables 16:9 and 16:10 widescreen rendering; 21:9 and 4:3 remain filtered.
- Single portable exe with a standard Win32 interface and Per-Monitor V2 DPI support.
- Validates file size, SHA256, and key bytes before patching; only a confirmed original `Engine.dll` is modified.
- Automatically backs up to `Engine.dll.bak_16x9_16x10` and supports one-click restore.
- Writes through a temporary file with atomic replacement, then verifies SHA256 again.
- Stops without touching any file if `FS.exe` is running or the file is locked.

## Interface

The tool uses a fixed-size 4:3 window that cannot be resized: the game cover is on the left, the game directory selector and run log are on the right, and "Restore Original / Install Patch" buttons are at the bottom right. Every result, file state, and SHA256 is written to the log for troubleshooting.

`FairStrikeWidePatch_EN.exe` keeps the same layout, coordinates, cover art, and DPI behaviour; only the title, labels, buttons, log lines, and message boxes are English. Its validation and write logic maps line for line to the Chinese build, including the order in which failure conditions are evaluated.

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
3. Select the game root directory (containing `FS.exe` and `Engine.dll`).
4. Click "Install Patch" and wait for the success message.

### Restore

1. Fully exit the game.
2. Open the tool, select the same directory, and click "Restore Original".
3. The tool restores from `Engine.dll.bak_16x9_16x10` first. If the backup is missing but the file is a known patched version, it rebuilds the original from known bytes.

## Validation and Backup

- Before patching, validates file size (2,457,600 bytes), SHA256, and key bytes at specific offsets.
- Creates a backup named `Engine.dll.bak_16x9_16x10` before any change.
- Writes through a temporary file with atomic replacement, then verifies SHA256 again.
- Core change: 21 bytes are replaced starting at `Engine.dll` offset `0x2B8B5`, and the constant at `0x1CA068` is restored to `0.75`.

Original SHA256: `1712EEB509A1C6E7487D226447AFA611E1668C230A90B3255ACDFBC8ED0C87B1`

Patched SHA256: `F060231968917110D51121579DDF114FB5C1B9BDB24C7D69E3378A552995BF16`

## FAQ

**The tool says the game is running and refuses to install.**  
Fully exit the game and end all `FS.exe` processes in Task Manager. When the game is running or the file is locked, the tool leaves every file untouched.

**Can I use 21:9 or 4:3?**  
No. The patch only allows 16:9 and 16:10; 21:9 and 4:3 remain filtered by the game.

**Where is the backup?**  
It is stored in the game directory as `Engine.dll.bak_16x9_16x10`. Do not delete it; it is used for restoring.

**Can I restore if the backup is lost?**  
If the current file is a known patched version, the tool can rebuild the original from known bytes. Otherwise, use Steam's "Verify integrity of game files" or reinstall the game.

**Does it modify other files?**  
No. Only `Engine.dll` is modified.

**Does it require administrator rights?**  
Usually not. If the game directory is protected and writing fails, run the tool as administrator.

**Which game versions are supported?**  
Only a Steam original `Engine.dll` that passes validation. Unknown versions or the old patch are rejected, and the tool will not force a change.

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

For copyright reasons, the repository does not include the game cover `src/assets/cover.jpg` or the icon extracted from the game, `src/assets/app.ico`. Place your own copies there before building, otherwise resource compilation will fail.

## Credits and License

- Unofficial patch; not affiliated with the game's developer or publisher.
- Thanks to the community for sharing widescreen patch ideas.
- Licensed under the MIT License; see [LICENSE](LICENSE).
- The repository contains only the tool source, build script, and compiled binary. It does not contain game binaries such as `Engine.dll` or `FS.exe`, nor game assets.
