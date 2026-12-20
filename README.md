<div align="center">

# 《空中打击：反恐战队》宽屏补丁

为 Steam 版启用 16:9 / 16:10 宽屏渲染

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="release v1.1.0" src="https://img.shields.io/badge/release-v1.1.0-2ea44f?style=flat-square"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="Windows 10/11 x64" src="https://img.shields.io/badge/Windows-10%2F11%20x64-0078D4?style=flat-square&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="portable single EXE" src="https://img.shields.io/badge/portable-single%20EXE-f9a825?style=flat-square"></a>
<img alt="native Win32 UI" src="https://img.shields.io/badge/UI-native%20Win32-6f42c1?style=flat-square">
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/blob/main/LICENSE"><img alt="MIT license" src="https://img.shields.io/github/license/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=license"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/stargazers"><img alt="GitHub stars" src="https://img.shields.io/github/stars/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=stars&logo=github"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases"><img alt="release downloads" src="https://img.shields.io/github/downloads/Aphelion0728/Fair-Strike-Widescreen-Patch/total?style=flat-square&label=downloads&logo=github"></a>

[下载](#下载) · [界面与操作](#界面与操作) · [常见问题](#常见问题) · [English](README.en.md)

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch.exe"><img alt="Download 中文版 Windows x64" src="https://img.shields.io/badge/Download-中文版%20Windows%20x64-2ea44f?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch_EN.exe"><img alt="Download English Windows x64" src="https://img.shields.io/badge/Download-English%20Windows%20x64-1f6feb?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0"><img alt="Download v1.1.0" src="https://img.shields.io/badge/Download-v1.1.0-181717?style=for-the-badge&logo=github&logoColor=white"></a>

</div>

---

**Fair Strike 宽屏补丁** 是一个非官方单文件工具，为《空中打击：反恐战队》（Fair Strike）Steam 版启用 16:9 / 16:10 宽屏渲染。选择游戏根目录并点击安装即可完成；工具会在修改前校验原版文件、自动备份，并支持随时还原。中文版与英文版两个 exe 并存，功能与校验逻辑完全一致，仅界面语言不同。

## 下载

**版本 1.1** · Windows 10 / 11 x64 · 无需 .NET、Python 或额外运行库 · 中文 / English 双界面

| 版本 | 文件 | 说明 |
| :--- | :--- | :--- |
| **中文版** | [`FairStrikeWidePatch.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch.exe) | 中文界面，单文件，下载后直接运行 |
| **英文版** | [`FairStrikeWidePatch_EN.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.1.0/FairStrikeWidePatch_EN.exe) | 全英文界面（标题、标签、按钮、日志与提示），单文件，下载后直接运行 |
| **Release 页面** | [v1.1.0](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.1.0) | 查看更新说明与校验信息 |

- 中文版：687,616 字节，SHA256：`EC5074796F348AC865E537FCB2FE82E82DA3704A727A95D6D4BC9CEAC10467AB`
- 英文版：695,808 字节，SHA256：`242F2930EA3ED207AEE8463E6BFBD0B98EF5D9EC5ADD7B8C4D7818B2A2094779`
- 两个 exe 的补丁字节、校验规则、备份文件名完全一致，任选其一即可；任一版本生成的备份都能被另一版本还原。
- 若 Windows SmartScreen 提示未知发布者，请核对 SHA256 后选择“更多信息 → 仍要运行”。

## 功能特性

- 支持 16:9 与 16:10 宽屏渲染；21:9、4:3 仍被过滤。
- 单文件 exe，免安装；标准 Win32 界面，支持 Per-Monitor V2 DPI。
- 修改前校验文件大小、SHA256 和关键偏移字节，只处理确认的原版 `Engine.dll`。
- 自动备份为 `Engine.dll.bak_16x9_16x10`，支持一键还原。
- 原子写入，并在写入后再次校验 SHA256。
- 检测到 `FS.exe` 运行或文件被占用时停止操作。

## 界面与操作

工具为固定尺寸窗口（4:3，不可拉伸）：左侧为游戏封面，右侧为游戏根目录选择与运行日志，右下角为“卸载补丁 / 安装补丁”（英文版为 “Restore Original / Install Patch”）。操作结果、文件状态和 SHA256 都会写入日志区，便于排查。

英文版 `FairStrikeWidePatch_EN.exe` 的布局、坐标、封面、DPI 行为与中文版一致，仅把标题、标签、按钮、日志与所有对话框提示替换为英文；校验与写入逻辑逐行对应，失败条件的判定顺序也完全相同。

## 1.1 更新内容

- 新增全英文界面版本 `FairStrikeWidePatch_EN.exe`，与中文版并存发布，两个 exe 共用同一套补丁字节与校验规则。
- 英文版日志、错误提示与结果对话框全部英文；中文版保持原有文案与行为不变。
- 两个版本都能识别并还原对方创建的同名备份 `Engine.dll.bak_16x9_16x10`。
- 构建脚本新增 `-Lang all|zh|en` 参数，可分别或同时产出两个 exe。

## 1.0 更新内容

- 首个公开版本：16:9 / 16:10 宽屏补丁、单文件 exe。
- 原版 SHA256 与字节校验、自动备份、原子写入与写后校验。
- 支持还原；无备份时可根据已知补丁版本重建原版。
- 游戏运行与文件占用检测；标准 Win32 界面与 Per-Monitor V2 DPI。

## 支持的分辨率

| 宽高比 | 示例 | 状态 |
| :--- | :--- | :--- |
| 16:9 | 1920×1080、2560×1440、3840×2160 | 支持 |
| 16:10 | 1920×1200、2560×1600 | 支持 |
| 21:9 | 2560×1080、3440×1440 | 不支持，继续过滤 |
| 4:3 | 1024×768、1600×1200 | 不支持，继续过滤 |

## 安装与还原

### 安装

1. 完全退出游戏，并在任务管理器中确认没有 `FS.exe` 残留进程。
2. 运行 `FairStrikeWidePatch.exe`（中文界面）或 `FairStrikeWidePatch_EN.exe`（英文界面）。
3. 选择游戏根目录（包含 `FS.exe` 与 `Engine.dll`）。
4. 点击“安装补丁”（英文版 “Install Patch”），等待成功提示。

### 还原

1. 完全退出游戏。
2. 打开工具，选择同一目录，点击“卸载补丁”。
3. 工具优先使用 `Engine.dll.bak_16x9_16x10` 还原；若备份不存在但文件是已知补丁版本，会依据已知字节重建原版。

## 校验与备份

- 修改前校验文件大小（2,457,600 字节）、SHA256 和关键偏移字节。
- 修改前自动备份为 `Engine.dll.bak_16x9_16x10`。
- 通过临时文件加原子替换写回，写入完成后再次校验 SHA256。
- 核心改动：`Engine.dll` 偏移 `0x2B8B5` 起 21 字节替换，`0x1CA068` 常量恢复为 `0.75`。

原版 SHA256：`1712EEB509A1C6E7487D226447AFA611E1668C230A90B3255ACDFBC8ED0C87B1`

补丁后 SHA256：`F060231968917110D51121579DDF114FB5C1B9BDB24C7D69E3378A552995BF16`

## 常见问题

**游戏提示正在运行，无法安装？**  
请完全退出游戏，并在任务管理器中结束所有 `FS.exe` 进程。工具检测到游戏运行或文件被占用时不会修改任何文件。

**21:9 或 4:3 能用吗？**  
不能。补丁只放行 16:9 与 16:10，21:9、4:3 仍会被游戏过滤。

**备份文件在哪里？**  
位于游戏目录，名称为 `Engine.dll.bak_16x9_16x10`。请勿删除，它用于还原。

**备份丢了还能还原吗？**  
如果当前文件是已知的补丁版本，工具可以依据已知字节重建原版；否则请使用 Steam 的“验证游戏文件完整性”或重新安装游戏。

**会修改其他文件吗？**  
不会。工具只修改 `Engine.dll`。

**需要管理员权限吗？**  
通常不需要。如果游戏目录受保护导致写入失败，请以管理员身份运行。

**支持哪些游戏版本？**  
仅支持通过校验的 Steam 原版 `Engine.dll`。未知版本或旧版补丁会被拒绝，工具不会强行修改。

## 从源码构建

需要 64 位 MinGW-w64（`g++`、`windres`）与 PowerShell。

```powershell
# 中文版 + 英文版
powershell -ExecutionPolicy Bypass -File build\build.ps1
# 只构建其中一个
powershell -ExecutionPolicy Bypass -File build\build.ps1 -Lang zh
powershell -ExecutionPolicy Bypass -File build\build.ps1 -Lang en
```

产物：`dist\FairStrikeWidePatch.exe`（中文界面）与 `dist\FairStrikeWidePatch_EN.exe`（英文界面）。

出于版权原因，仓库不包含游戏封面 `src/assets/cover.jpg` 和从游戏提取的图标 `src/assets/app.ico`。构建前请自行放入这两个文件，否则资源编译会失败。

## 致谢与许可

- 非官方补丁，与游戏开发商、发行商无关。
- 感谢社区对宽屏补丁思路的分享。
- 本项目使用 MIT 许可证，详见 [LICENSE](LICENSE)。
- 仓库仅包含工具源码、构建脚本和编译产物，不包含 `Engine.dll`、`FS.exe` 等游戏二进制或游戏素材。
