<div align="center">

# 《空中打击：反恐战队》宽屏补丁 + 键位修复

为 Steam 版启用 16:9 / 16:10 宽屏渲染，并让游戏内键位在重启后保留

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="release v1.2.0" src="https://img.shields.io/badge/release-v1.2.0-2ea44f?style=flat-square"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="Windows 10/11 x64" src="https://img.shields.io/badge/Windows-10%2F11%20x64-0078D4?style=flat-square&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="portable single EXE" src="https://img.shields.io/badge/portable-single%20EXE-f9a825?style=flat-square"></a>
<img alt="native Win32 UI" src="https://img.shields.io/badge/UI-native%20Win32-6f42c1?style=flat-square">
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/blob/main/LICENSE"><img alt="MIT license" src="https://img.shields.io/github/license/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=license"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/stargazers"><img alt="GitHub stars" src="https://img.shields.io/github/stars/Aphelion0728/Fair-Strike-Widescreen-Patch?style=flat-square&label=stars&logo=github"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases"><img alt="release downloads" src="https://img.shields.io/github/downloads/Aphelion0728/Fair-Strike-Widescreen-Patch/total?style=flat-square&label=downloads&logo=github"></a>

[下载](#下载) · [界面与操作](#界面与操作) · [常见问题](#常见问题) · [English](README.en.md)

<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch.exe"><img alt="Download 中文版 Windows x64" src="https://img.shields.io/badge/Download-中文版%20Windows%20x64-2ea44f?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch_EN.exe"><img alt="Download English Windows x64" src="https://img.shields.io/badge/Download-English%20Windows%20x64-1f6feb?style=for-the-badge&logo=windows&logoColor=white"></a>
<a href="https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0"><img alt="Download v1.2.0" src="https://img.shields.io/badge/Download-v1.2.0-181717?style=for-the-badge&logo=github&logoColor=white"></a>

</div>

---

**Fair Strike 宽屏补丁 + 键位修复** 是一个非官方单文件工具，为《空中打击：反恐战队》（Fair Strike）Steam 版同时完成两件事：启用 16:9 / 16:10 宽屏渲染，并修复“改完键位重启就恢复默认”的问题。选择游戏根目录、点击一次安装即可完成；工具会在修改前逐个校验原版文件、各自备份，并支持一键还原。中文版与英文版两个 exe 并存，功能与校验逻辑完全一致，仅界面语言不同。

## 下载

**版本 1.2** · Windows 10 / 11 x64 · 无需 .NET、Python 或额外运行库 · 中文 / English 双界面

| 版本 | 文件 | 说明 |
| :--- | :--- | :--- |
| **中文版** | [`FairStrikeWidePatch.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch.exe) | 中文界面，单文件，下载后直接运行 |
| **英文版** | [`FairStrikeWidePatch_EN.exe`](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/download/v1.2.0/FairStrikeWidePatch_EN.exe) | 全英文界面（标题、标签、按钮、日志与提示），单文件，下载后直接运行 |
| **Release 页面** | [v1.2.0](https://github.com/Aphelion0728/Fair-Strike-Widescreen-Patch/releases/tag/v1.2.0) | 查看更新说明与校验信息 |

- 中文版：752,640 字节，SHA256：`FE0B6DF57722BCE405BB971F45DF1447DEC758D77660216B996A530BBB6B58F9`
- 英文版：764,416 字节，SHA256：`ECFD04E2129E10BFE80E3C3DE99B3824F28FF76FEE9B229736EDD1B937EC1305`
- 两个 exe 的补丁字节、校验规则、备份文件名完全一致，任选其一即可；任一版本生成的备份都能被另一版本还原。
- 若 Windows SmartScreen 提示未知发布者，请核对 SHA256 后选择“更多信息 → 仍要运行”。

## 功能特性

- 支持 16:9 与 16:10 宽屏渲染；21:9、4:3 仍被过滤。
- 修复键位持久化：游戏内 Settings → Controls 改键并点击 Apply 后，重启不再恢复默认。
- 一次点击同时应用宽屏补丁与键位修复；逐文件校验原版、各自备份，可一键全部还原。
- 单文件 exe，免安装；标准 Win32 界面，支持 Per-Monitor V2 DPI。
- 修改前校验文件大小、SHA256 和关键偏移字节，只处理确认的原版 `Engine.dll` 与两个原版脚本。
- 自动备份为 `Engine.dll.bak_16x9_16x10`、`GameSettings.script.bak_16x9_16x10`、`Common\SettingsMenu.script.bak_16x9_16x10`，支持一键还原。
- 原子写入，并在写入后再次校验 SHA256；脚本写入失败时自动回滚。
- 安装/还原后让脚本时间戳新于编译缓存，触发引擎重新编译；绝不删除 `Cache`（删除该缓存会导致游戏栈溢出崩溃）。
- 检测到 `FS.exe` 运行或文件被占用时停止操作。

## 界面与操作

工具为固定尺寸窗口（4:3，不可拉伸）：左侧为游戏封面，右侧为游戏根目录选择与运行日志，右下角为“卸载补丁 / 安装补丁”（英文版为 “Restore Original / Install Patch”）。日志会同时显示 `Engine.dll` 与两个脚本的当前状态、备份校验结果和 SHA256，便于排查。

英文版 `FairStrikeWidePatch_EN.exe` 的布局、坐标、封面、DPI 行为与中文版一致，仅把标题、标签、按钮、日志与所有对话框提示替换为英文；校验与写入逻辑逐行对应，失败条件的判定顺序也完全相同。

## 1.2 更新内容

- 集成“键位持久化修复”：替换 `GameSettings.script` 与 `Common\SettingsMenu.script`，让游戏在 Apply 时把键位写入 `HKCU\Software\G5 Software\Fair Strike` 的 `FSB_*` 值，并在启动时读回。
- 一次点击同时完成宽屏补丁与键位修复；两者各自校验、各自备份，可一键全部还原。
- 正确识别混合状态：仅打了宽屏、仅打了键位修复、两者都已安装、旧版 16:9 补丁、未知文件，均不会误判或重复写入。
- 脚本写入后自动把时间戳调整为新于 `Cache\*script.cache`，引擎会重新编译；还原时同样处理，且不会删除缓存。
- 卸载时清理键位修复写入的 `FSB_*` 注册表值，并显示清理数量。
- 两个脚本以内置资源形式打包，运行时先按 SHA256 校验，损坏的构建不会写入游戏目录。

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
3. 选择游戏根目录（包含 `FS.exe`、`Engine.dll` 以及两个 `.script`）。
4. 点击“安装补丁”（英文版 “Install Patch”），等待成功提示。宽屏补丁与键位修复会一次完成。

### 还原

1. 完全退出游戏。
2. 打开工具，选择同一目录，点击“卸载补丁”。
3. 工具优先使用各自的备份还原 `Engine.dll` 与两个脚本；若备份不存在但文件是已知补丁版本，会依据内置原版重建。
4. 同时删除键位修复写入的 `FSB_*` 注册表值，恢复为“从未保存过键位”的状态。

### 使用键位修复

1. 启动游戏 → Settings → Controls，修改键位。
2. 点击 **Apply**（游戏唯一提交键位的地方）。
3. 退出并重新启动，键位会从注册表恢复。只改键位不点 Apply 不会保存。

## 校验与备份

- 修改前校验 `Engine.dll` 大小（2,457,600 字节）、SHA256 和关键偏移字节。
- 两个脚本按 SHA256 识别为原版 / 已修复 / 未知；未知版本、缺失文件或无效备份一律拒绝操作。
- 修改前自动备份为同名 `.bak_16x9_16x10`：`Engine.dll`、`GameSettings.script`、`Common\SettingsMenu.script` 各自独立。
- 通过临时文件加原子替换写回，写入完成后再次校验 SHA256；脚本写入失败会自动回滚到原版。
- 脚本写入后把时间戳更新为新于 `Cache\GameSettingsscript.cache` / `Cache\CommonSettingsMenuscript.cache`，让引擎重新编译；缓存文件本身保持不动。
- 核心改动：`Engine.dll` 偏移 `0x2B8B5` 起 21 字节替换，`0x1CA068` 常量恢复为 `0.75`。

原版 / 补丁后 SHA256：

| 文件 | 原版 | 补丁后 |
| :--- | :--- | :--- |
| `Engine.dll` | `1712EEB509A1C6E7487D226447AFA611E1668C230A90B3255ACDFBC8ED0C87B1` | `F060231968917110D51121579DDF114FB5C1B9BDB24C7D69E3378A552995BF16` |
| `GameSettings.script` | `EB68EF79A5B0E25F9D76B743F5CE6FEC0843C54AFE01C98EB3407E436565E91F` | `2796C38324FFCA662E1249C52FC9289D67B8E15D2533A90310C8911FDBEF8AEF` |
| `Common\SettingsMenu.script` | `DFB94A6DE4C8FA3D9918286148D43E5DCAAE1243012EC266D4FF8BEFF813AE2D` | `A3E58C0FB015A9A2352468542A89F9015952A60EC5DFA9633253411DE8051F50` |

## 常见问题

**游戏提示正在运行，无法安装？**  
请完全退出游戏，并在任务管理器中结束所有 `FS.exe` 进程。工具检测到游戏运行或文件被占用时不会修改任何文件。

**21:9 或 4:3 能用吗？**  
不能。补丁只放行 16:9 与 16:10，21:9、4:3 仍会被游戏过滤。

**备份文件在哪里？**  
位于游戏目录，名称为 `Engine.dll.bak_16x9_16x10`、`GameSettings.script.bak_16x9_16x10` 和 `Common\SettingsMenu.script.bak_16x9_16x10`。请勿删除，它们用于还原。

**备份丢了还能还原吗？**  
如果当前文件是已知的补丁版本，工具可以依据内置原版重建；否则请使用 Steam 的“验证游戏文件完整性”或重新安装游戏。

**键位还是不保存？**  
必须在 Settings → Controls 里点 **Apply** 才会写入（这是游戏唯一的提交点）。另外 Steam“验证游戏文件完整性”会覆盖被修改的脚本，需要重新安装本工具。

**为什么不能删 Cache 里的脚本缓存？**  
实测直接删除 `Cache\GameSettingsscript.cache` 会导致游戏启动时栈溢出崩溃；本工具只更新时间戳让引擎重新编译，不会动缓存文件。

**会修改其他文件吗？**  
只修改 `Engine.dll` 和两个脚本 `GameSettings.script`、`Common\SettingsMenu.script`。还原时还会清理本工具写入的 `FSB_*` 注册表值。

**需要管理员权限吗？**  
通常不需要。如果游戏目录受保护导致写入失败，请以管理员身份运行。

**支持哪些游戏版本？**  
仅支持通过校验的 Steam 原版 `Engine.dll` 与两个原版脚本。未知版本或旧版补丁会被拒绝，工具不会强行修改。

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

出于版权原因，仓库不包含游戏封面 `src/assets/cover.jpg`、图标 `src/assets/app.ico`，以及键位修复所需的两组脚本原件 `src/assets/keyfix/`（`GameSettings.script.orig/.patched`、`SettingsMenu.script.orig/.patched`）。构建前请自行放入这些文件，否则资源编译会失败。

## 致谢与许可

- 非官方补丁，与游戏开发商、发行商无关。
- 感谢社区对宽屏补丁思路的分享。
- 本项目使用 MIT 许可证，详见 [LICENSE](LICENSE)。
- 仓库仅包含工具源码、构建脚本和编译产物，不包含 `Engine.dll`、`FS.exe` 等游戏二进制或游戏素材。
