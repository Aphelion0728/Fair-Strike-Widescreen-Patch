<div align="center">

# Fair Strike Widescreen Patch

[中文](README.md) · **English**

Windows 10 / 11 x64 · Single EXE · MIT

[Download](#download) · [Install & Restore](#install-and-restore) · [FAQ](#faq) · [Build](#build-from-source)

</div>

---

**Fair Strike Widescreen Patch** is an unofficial single-file tool that enables 16:9 / 16:10 widescreen rendering for the Steam version of *Fair Strike*. Select the game root directory and click Install. The tool validates the original file, creates a backup before modifying anything, and can restore the original at any time.

## Download

**Version 1.0** · Windows 10 / 11 x64 · No .NET, Python, or extra runtime required

| Source | File | Purpose |
| :--- | :--- | :--- |
| **GitHub Releases** | [`FairStrikeWidePatch.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.0.0/FairStrikeWidePatch.exe) | Single file; download and run |
| **Release page** | [v1.0.0](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.0.0) | Release notes and checksum |

- File size: 687,616 bytes
- SHA256: `EC5074796F348AC865E537FCB2FE82E82DA3704A727A95D6D4BC9CEAC10467AB`
- If Windows SmartScreen reports an unknown publisher, verify the SHA256, then choose "More info → Run anyway".

## Features

- Enables 16:9 and 16:10 widescreen rendering; 21:9 and 4:3 remain filtered.
- Single portable exe with a standard Win32 interface and Per-Monitor V2 DPI support.
- Validates file size, SHA256, and key bytes before patching; only a confirmed original `Engine.dll` is modified.
- Automatically backs up to `Engine.dll.bak_16x9_16x10` and supports one-click restore.
- Writes through a temporary file with atomic replacement, then verifies SHA256 again.
- Stops without touching any file if `FS.exe` is running or the file is locked.

## Interface

The tool uses a fixed-size window: the game cover is on the left, the game directory selector and run log are on the right, and "Uninstall Patch / Install Patch" buttons are at the bottom right. Every result, file state, and SHA256 is written to the log for troubleshooting.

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
2. Run `FairStrikeWidePatch.exe`.
3. Select the game root directory (containing `FS.exe` and `Engine.dll`).
4. Click "Install Patch" and wait for the success message.

### Restore

1. Fully exit the game.
2. Open the tool, select the same directory, and click "Uninstall Patch".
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
powershell -ExecutionPolicy Bypass -File build\build.ps1
```

Output: `dist\FairStrikeWidePatch.exe`.

For copyright reasons, the repository does not include the game cover `src/assets/cover.jpg` or the icon extracted from the game, `src/assets/app.ico`. Place your own copies there before building, otherwise resource compilation will fail.

## Credits and License

- Unofficial patch; not affiliated with the game's developer or publisher.
- Thanks to the community for sharing widescreen patch ideas.
- Licensed under the MIT License; see [LICENSE](LICENSE).
- The repository contains only the tool source, build script, and compiled binary. It does not contain game binaries such as `Engine.dll` or `FS.exe`, nor game assets.
