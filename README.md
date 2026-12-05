# Fair Strike 宽屏补丁工具

非官方工具，用于为《空中打击：反恐战队》（Fair Strike）启用 16:9 / 16:10 宽屏渲染，同时保持 21:9、4:3 仍被过滤。

English: [README.en.md](README.en.md)

## 支持的分辨率

- 16:9：1920×1080、2560×1440、3840×2160 等
- 16:10：1920×1200、2560×1600 等
- 不支持：21:9、4:3（补丁会继续过滤这些宽高比）

## 使用方法

### 安装

1. 完全退出游戏，并在任务管理器中确认没有 `FS.exe` 残留进程。
2. 运行 `FairStrikeWidePatch.exe`。
3. 选择游戏根目录（包含 `FS.exe` 与 `Engine.dll`）。
4. 点击“安装补丁”，等待成功提示。

### 还原

1. 完全退出游戏。
2. 打开工具并选择同一目录，点击“卸载补丁”。
3. 优先使用同目录备份 `Engine.dll.bak_16x9_16x10` 还原；若备份不存在但文件是已知补丁版本，工具会依据已知字节重建原版。

## 校验与备份

- 修改前校验文件大小（2,457,600 字节）、SHA256 及关键偏移字节，只处理确认的原版文件。
- 修改前自动备份为 `Engine.dll.bak_16x9_16x10`。
- 使用临时文件加原子替换写回，写入完成后再次校验 SHA256。
- 检测到 `FS.exe` 正在运行或文件被占用时停止操作，不改动任何文件。
- 核心改动：`Engine.dll` 偏移 `0x2B8B5` 起 21 字节替换，`0x1CA068` 常量恢复为 `0.75`。

原版 SHA256：`1712EEB509A1C6E7487D226447AFA611E1668C230A90B3255ACDFBC8ED0C87B1`

补丁后 SHA256：`F060231968917110D51121579DDF114FB5C1B9BDB24C7D69E3378A552995BF16`

## 系统要求

- Windows 10 / 11（64 位）
- 已安装《空中打击：反恐战队》
- 无需 .NET、Python 或额外运行库；发布版为单个 exe

## 从源码构建

需要 64 位 MinGW-w64（`g++`、`windres`）与 PowerShell。

```powershell
powershell -ExecutionPolicy Bypass -File build\build.ps1
```

产物：`dist\FairStrikeWidePatch.exe`。

注意：出于版权原因，仓库不包含游戏封面 `src/assets/cover.jpg` 和从游戏提取的图标 `src/assets/app.ico`。构建前请自行放入这两个文件（可从你自己的游戏文件中提取），否则资源编译会失败。

## 下载 1.0

- Release：https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.0.0
- 附件：`FairStrikeWidePatch.exe`
- SHA256：`EC5074796F348AC865E537FCB2FE82E82DA3704A727A95D6D4BC9CEAC10467AB`

## 说明

- 非官方补丁，与游戏开发商、发行商无关。
- 使用前请保留原版文件；工具会自动备份，但仍建议自行备份 `Engine.dll`。
- 仓库仅包含工具源码、构建脚本和编译产物，不包含 `Engine.dll`、`FS.exe` 等游戏二进制或游戏素材。
