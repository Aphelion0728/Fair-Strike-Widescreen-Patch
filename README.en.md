[中文](README.md) | **English**

# Fair Strike Widescreen Patch

Unofficial tool that enables 16:9 / 16:10 widescreen rendering for Fair Strike while still filtering 21:9 and 4:3.

## Supported Resolutions

- 16:9: 1920×1080, 2560×1440, 3840×2160, etc.
- 16:10: 1920×1200, 2560×1600, etc.
- Not supported: 21:9 and 4:3 (the patch keeps filtering these aspect ratios)

## Usage

### Install

1. Fully exit the game and make sure no `FS.exe` process remains in Task Manager.
2. Run `FairStrikeWidePatch.exe`.
3. Select the game root directory (the folder containing `FS.exe` and `Engine.dll`).
4. Click "Install Patch" and wait for the success message.

### Restore

1. Fully exit the game.
2. Open the tool, select the same directory, and click "Uninstall Patch".
3. The tool restores from `Engine.dll.bak_16x9_16x10` in the same directory. If the backup is missing but the file is a known patched version, it rebuilds the original from known bytes.

## Validation and Backup

- Before patching, the tool validates file size (2,457,600 bytes), SHA256, and key bytes at specific offsets. Only a confirmed original file is modified.
- A backup named `Engine.dll.bak_16x9_16x10` is created before any change.
- The file is written through a temporary file and atomic replacement, then its SHA256 is verified again.
- If `FS.exe` is running or the file is locked, the tool stops and leaves all files untouched.
- Core change: 21 bytes are replaced starting at `Engine.dll` offset `0x2B8B5`, and the constant at `0x1CA068` is restored to `0.75`.

Original SHA256: `1712EEB509A1C6E7487D226447AFA611E1668C230A90B3255ACDFBC8ED0C87B1`

Patched SHA256: `F060231968917110D51121579DDF114FB5C1B9BDB24C7D69E3378A552995BF16`

## Requirements

- Windows 10 / 11 (64-bit)
- Fair Strike installed
- No .NET, Python, or extra runtime required; the release is a single exe

## Building From Source

Requires 64-bit MinGW-w64 (`g++`, `windres`) and PowerShell.

```powershell
powershell -ExecutionPolicy Bypass -File build\build.ps1
```

Output: `dist\FairStrikeWidePatch.exe`.

Note: for copyright reasons, the repository does not include the game cover `src/assets/cover.jpg` or the icon extracted from the game, `src/assets/app.ico`. Place your own copies of these two files there before building (they can be extracted from your game files), otherwise resource compilation will fail.

## Download 1.0

- Release: https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.0.0
- Asset: `FairStrikeWidePatch.exe`
- SHA256: `EC5074796F348AC865E537FCB2FE82E82DA3704A727A95D6D4BC9CEAC10467AB`

## Notes

- Unofficial patch; not affiliated with the game's developer or publisher.
- Keep your original files. The tool creates a backup automatically, but backing up `Engine.dll` yourself is still recommended.
- The repository contains only the tool source, build script, and compiled binary. It does not contain game binaries such as `Engine.dll` or `FS.exe`, nor game assets.
