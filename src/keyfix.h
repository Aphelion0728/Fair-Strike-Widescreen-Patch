// keyfix.h -- control-binding persistence fix bundled with the widescreen patch.
//
// Included from main.cpp (Chinese build) and main_en.cpp (English build) after the
// shared file/hash helpers, because it reuses ReadFileAll / Sha256Hex /
// WriteFileAtomic / FileExists / Join / Fmt / Win32ErrorText.
//
// The fix consists of two replacement game scripts stored as RCDATA:
//   GameSettings.script          (plain UTF-8   -> persists/loads bindings)
//   Common\SettingsMenu.script   (gzip         -> saves bindings on Apply)
// Both blobs are verified against the expected SHA256 at startup, so a corrupted
// build can never write garbage into the game folder.

#pragma once

// ---------------------------------------------------------------- keyfix state

static const wchar_t* kKfGsOrigSha =
    L"EB68EF79A5B0E25F9D76B743F5CE6FEC0843C54AFE01C98EB3407E436565E91F";
static const wchar_t* kKfGsPatchedSha =
    L"2796C38324FFCA662E1249C52FC9289D67B8E15D2533A90310C8911FDBEF8AEF";
static const wchar_t* kKfSmOrigSha =
    L"DFB94A6DE4C8FA3D9918286148D43E5DCAAE1243012EC266D4FF8BEFF813AE2D";
static const wchar_t* kKfSmPatchedSha =
    L"A3E58C0FB015A9A2352468542A89F9015952A60EC5DFA9633253411DE8051F50";

enum class ScriptState { Missing, Error, Original, Patched, Unknown };

static const wchar_t* ScriptStateName(ScriptState s)
{
    switch (s) {
    case ScriptState::Original: return L"original";
    case ScriptState::Patched: return L"patched";
    case ScriptState::Unknown: return L"unknown";
    case ScriptState::Missing: return L"missing";
    default: return L"error";
    }
}

struct ScriptInfo {
    bool settingsMenu = false;
    ScriptState state = ScriptState::Missing;
    std::wstring relName;
    std::wstring path;
    std::wstring backupPath;
    unsigned long long size = 0;
    std::wstring sha;
    std::wstring error;
    bool backupExists = false;
    bool backupValid = false;
};

struct KeyFixStatus {
    ScriptInfo gs;
    ScriptInfo sm;
    bool anyPatched() const
    {
        return gs.state == ScriptState::Patched || sm.state == ScriptState::Patched;
    }
    bool allPatched() const
    {
        return gs.state == ScriptState::Patched && sm.state == ScriptState::Patched;
    }
    bool bad() const
    {
        const ScriptState badStates[] = {ScriptState::Missing, ScriptState::Error,
                                         ScriptState::Unknown};
        for (ScriptState b : badStates)
            if (gs.state == b || sm.state == b)
                return true;
        return false;
    }
};

static std::wstring KfText(bool en, const wchar_t* zh, const wchar_t* eng)
{
    return en ? std::wstring(eng) : std::wstring(zh);
}

struct KeyFixAssets {
    std::vector<BYTE> gsOrig;
    std::vector<BYTE> gsPatched;
    std::vector<BYTE> smOrig;
    std::vector<BYTE> smPatched;
    bool ok = false;
    std::wstring errorZh;
    std::wstring errorEn;
};

static bool KfLoadResource(int id, std::vector<BYTE>& out)
{
    HINSTANCE inst = GetModuleHandleW(nullptr);
    HRSRC res = FindResourceW(inst, MAKEINTRESOURCEW(id), RT_RCDATA);
    if (!res)
        return false;
    DWORD size = SizeofResource(inst, res);
    HGLOBAL mem = LoadResource(inst, res);
    const BYTE* data = mem ? (const BYTE*)LockResource(mem) : nullptr;
    if (!data || size == 0)
        return false;
    out.assign(data, data + size);
    return true;
}

static const KeyFixAssets& KfAssets()
{
    static KeyFixAssets a;
    static bool loaded = false;
    if (loaded)
        return a;
    loaded = true;

    struct Entry {
        int id;
        const wchar_t* sha;
        const wchar_t* nameZh;
        const wchar_t* nameEn;
        std::vector<BYTE>* dst;
    };
    Entry table[] = {
        {IDR_GS_ORIG, kKfGsOrigSha, L"GameSettings.script 原版", L"GameSettings.script original",
         &a.gsOrig},
        {IDR_GS_PATCHED, kKfGsPatchedSha, L"GameSettings.script 键位修复版",
         L"GameSettings.script fixed", &a.gsPatched},
        {IDR_SM_ORIG, kKfSmOrigSha, L"SettingsMenu.script 原版", L"SettingsMenu.script original",
         &a.smOrig},
        {IDR_SM_PATCHED, kKfSmPatchedSha, L"SettingsMenu.script 键位修复版",
         L"SettingsMenu.script fixed", &a.smPatched},
    };
    for (const Entry& e : table) {
        if (!KfLoadResource(e.id, *e.dst)) {
            a.errorZh = Fmt(L"内置资源缺失：%ls。请重新下载本工具。", e.nameZh);
            a.errorEn = Fmt(L"Embedded resource missing: %ls. Download this tool again.", e.nameEn);
            return a;
        }
        std::wstring sha;
        if (!Sha256Hex(e.dst->data(), e.dst->size(), sha) || sha != e.sha) {
            a.errorZh = Fmt(L"内置资源校验失败：%ls。请重新下载本工具。", e.nameZh);
            a.errorEn = Fmt(L"Embedded resource verification failed: %ls. Download this tool again.",
                            e.nameEn);
            return a;
        }
    }
    a.ok = true;
    return a;
}

static std::wstring KfScriptName(const ScriptInfo& s)
{
    return s.relName;
}

static ScriptInfo KfInspectOne(const std::wstring& dir, bool settingsMenu)
{
    ScriptInfo s;
    s.settingsMenu = settingsMenu;
    s.relName = settingsMenu ? L"Common\\SettingsMenu.script" : L"GameSettings.script";
    s.path = settingsMenu ? Join(Join(dir, L"Common"), L"SettingsMenu.script")
                          : Join(dir, L"GameSettings.script");
    s.backupPath = s.path + kBackupSuffix;
    const wchar_t* origSha = settingsMenu ? kKfSmOrigSha : kKfGsOrigSha;
    const wchar_t* patchSha = settingsMenu ? kKfSmPatchedSha : kKfGsPatchedSha;

    if (!FileExists(s.path)) {
        s.state = ScriptState::Missing;
        return s;
    }
    std::vector<BYTE> data;
    std::wstring err;
    if (!ReadFileAll(s.path, data, err)) {
        s.state = ScriptState::Error;
        s.error = err;
        return s;
    }
    s.size = (unsigned long long)data.size();
    if (!Sha256Hex(data.data(), data.size(), s.sha)) {
        s.state = ScriptState::Error;
        s.error = L"无法计算脚本的 SHA256。";
        return s;
    }
    if (s.sha == origSha)
        s.state = ScriptState::Original;
    else if (s.sha == patchSha)
        s.state = ScriptState::Patched;
    else
        s.state = ScriptState::Unknown;

    if (FileExists(s.backupPath)) {
        s.backupExists = true;
        std::vector<BYTE> b;
        std::wstring berr;
        std::wstring bsha;
        if (ReadFileAll(s.backupPath, b, berr) && Sha256Hex(b.data(), b.size(), bsha))
            s.backupValid = (bsha == origSha);
    }
    return s;
}

static KeyFixStatus KfInspectStatus(const std::wstring& dir)
{
    KeyFixStatus st;
    st.gs = KfInspectOne(dir, false);
    st.sm = KfInspectOne(dir, true);
    return st;
}

static std::wstring KfOneLineState(const ScriptInfo& s, bool en)
{
    switch (s.state) {
    case ScriptState::Original:
        return KfText(en, L"原版（未修复）", L"original (not fixed)");
    case ScriptState::Patched:
        return KfText(en, L"已修复", L"fixed");
    case ScriptState::Unknown:
        return KfText(en, L"与已知版本不一致", L"unknown version");
    case ScriptState::Missing:
        return KfText(en, L"缺失", L"missing");
    default:
        return KfText(en, L"无法读取", L"unreadable");
    }
}

static std::wstring KfStatusText(const KeyFixStatus& st, bool en)
{
    if (st.bad()) {
        if (st.gs.state == ScriptState::Missing || st.sm.state == ScriptState::Missing)
            return KfText(en,
                          L"键位修复：未找到脚本文件（GameSettings.script 或 Common\\SettingsMenu.script）。",
                          L"Control fix: game scripts not found (GameSettings.script or "
                          L"Common\\SettingsMenu.script).");
        if (st.gs.state == ScriptState::Error || st.sm.state == ScriptState::Error)
            return KfText(en, L"键位修复：无法读取脚本文件。",
                          L"Control fix: the game scripts cannot be read.");
        return KfText(en, L"键位修复：脚本与已知版本不一致，操作已停止。",
                      L"Control fix: scripts do not match a known version, so changes are blocked.");
    }
    if (st.allPatched())
        return KfText(en, L"键位修复：已安装（键位会保存并在重启后恢复）。",
                      L"Control fix: installed (bindings persist across restarts).");
    if (!st.anyPatched())
        return KfText(en, L"键位修复：未安装（两个脚本均为原版）。",
                      L"Control fix: not installed (both scripts are original).");
    return KfText(en, L"键位修复：部分安装（", L"Control fix: partially installed (") +
           KfScriptName(st.gs) + L" " +
           KfOneLineState(st.gs, en) + L"，" + KfScriptName(st.sm) + L" " +
           KfOneLineState(st.sm, en) + KfText(en, L"）。", L").");
}

static std::wstring KfStatusDetail(const KeyFixStatus& st, bool en)
{
    std::wstring s;
    s += KfScriptName(st.gs) + L"：" + KfOneLineState(st.gs, en);
    if (st.gs.backupExists)
        s += st.gs.backupValid ? KfText(en, L"（备份有效）", L" (backup verified)")
                               : KfText(en, L"（备份无效）", L" (backup invalid)");
    s += L"\r\n";
    s += KfScriptName(st.sm) + L"：" + KfOneLineState(st.sm, en);
    if (st.sm.backupExists)
        s += st.sm.backupValid ? KfText(en, L"（备份有效）", L" (backup verified)")
                               : KfText(en, L"（备份无效）", L" (backup invalid)");
    s += L"\r\n";
    return s;
}

// ---------------------------------------------------------------- keyfix helpers

static bool KfWritable(const std::wstring& path, bool en, std::wstring& err)
{
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        CloseHandle(h);
        return true;
    }
    DWORD e = GetLastError();
    if (e == ERROR_SHARING_VIOLATION || e == ERROR_LOCK_VIOLATION) {
        err = KfText(en, L"脚本正被其他程序占用（游戏可能仍在运行）。请关闭游戏后重试。",
                     L"The script is in use by another program (the game may still be running). "
                     L"Close the game and try again.");
    } else if (e == ERROR_ACCESS_DENIED) {
        err = KfText(en, L"没有写入脚本的权限。请尝试以管理员身份运行本工具。",
                     L"No permission to write the script. Try running this tool as administrator.");
    } else {
        err = Fmt(en ? L"Cannot write %ls: %ls" : L"无法写入 %ls：%ls", path.c_str(),
                  Win32ErrorText(e).c_str());
    }
    return false;
}

static ULARGE_INTEGER KfToU64(const FILETIME& ft)
{
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return u;
}

// Makes the script newer than its compiled cache so the engine recompiles it.
// The cache itself must never be deleted (deleting it crashes this game).
static void KfBumpTimestamp(const std::wstring& dir, const ScriptInfo& s)
{
    std::wstring cacheName =
        s.settingsMenu ? L"CommonSettingsMenuscript.cache" : L"GameSettingsscript.cache";
    std::wstring cachePath = Join(Join(dir, L"Cache"), cacheName.c_str());

    FILETIME nowFt = {};
    GetSystemTimeAsFileTime(&nowFt);
    ULARGE_INTEGER want = KfToU64(nowFt);

    WIN32_FILE_ATTRIBUTE_DATA fad = {};
    if (GetFileAttributesExW(cachePath.c_str(), GetFileExInfoStandard, &fad)) {
        ULARGE_INTEGER c = KfToU64(fad.ftLastWriteTime);
        c.QuadPart += 20000000ULL; // 2 seconds, in 100 ns units
        if (c.QuadPart > want.QuadPart)
            want = c;
    }

    HANDLE h = CreateFileW(s.path.c_str(), FILE_WRITE_ATTRIBUTES,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return;
    FILETIME w = {};
    w.dwLowDateTime = want.LowPart;
    w.dwHighDateTime = want.HighPart;
    SetFileTime(h, nullptr, nullptr, &w);
    CloseHandle(h);
}

static bool KfVerifyFile(const std::wstring& path, const wchar_t* expectSha)
{
    std::vector<BYTE> data;
    std::wstring err;
    std::wstring sha;
    return ReadFileAll(path, data, err) && Sha256Hex(data.data(), data.size(), sha) &&
           sha == expectSha;
}

// ---------------------------------------------------------------- keyfix operations

// Validates the two scripts (and their backups) before anything is modified.
static bool KfPrecheckInstall(const std::wstring& dir, bool en, KeyFixStatus& st,
                              std::wstring& err)
{
    const KeyFixAssets& a = KfAssets();
    if (!a.ok) {
        err = en ? a.errorEn : a.errorZh;
        return false;
    }
    st = KfInspectStatus(dir);
    const ScriptInfo* items[] = {&st.gs, &st.sm};
    for (const ScriptInfo* s : items) {
        switch (s->state) {
        case ScriptState::Missing:
            err = Fmt(en ? L"%ls was not found.\r\nRun \"Verify integrity of game files\" in "
                           L"Steam, then try again."
                         : L"未找到脚本文件 %ls。\r\n请先在 Steam 中“验证游戏文件完整性”，再重新运行本工具。",
                      KfScriptName(*s).c_str());
            return false;
        case ScriptState::Error:
            err = s->error;
            return false;
        case ScriptState::Unknown:
            err = Fmt(en ? L"%ls does not match a known version, so it was not touched.\r\n"
                           L"Run \"Verify integrity of game files\" in Steam, or restore the "
                           L"original script, then try again."
                         : L"脚本 %ls 与已知版本不一致，为避免损坏游戏已停止操作。\r\n"
                           L"请先在 Steam 中“验证游戏文件完整性”，或还原原始脚本后重试。",
                      KfScriptName(*s).c_str());
            return false;
        case ScriptState::Original:
            if (s->backupExists && !s->backupValid) {
                err = Fmt(en ? L"A backup of %ls already exists but is not the original script:\r\n"
                               L"%ls\r\n\r\nTo avoid overwriting it, nothing was changed."
                             : L"脚本备份已存在，但内容不是原版：\r\n%ls\r\n"
                               L"对应脚本：%ls\r\n\r\n为避免覆盖该备份，已停止操作。",
                          s->backupPath.c_str(), KfScriptName(*s).c_str());
                return false;
            }
            break;
        case ScriptState::Patched:
            break;
        }
    }
    return true;
}

// Writes the fixed scripts. Only scripts that are still original are touched.
// On failure every file written by this call is restored to its original bytes.
static bool KfInstall(const std::wstring& dir, bool en, const KeyFixStatus& st,
                      std::wstring& summary, std::wstring& err)
{
    const KeyFixAssets& a = KfAssets();
    if (!a.ok) {
        err = en ? a.errorEn : a.errorZh;
        return false;
    }

    struct Item {
        const ScriptInfo* info;
        const std::vector<BYTE>* orig;
        const std::vector<BYTE>* fixed;
        const wchar_t* origSha;
        const wchar_t* fixedSha;
    };
    Item items[] = {
        {&st.gs, &a.gsOrig, &a.gsPatched, kKfGsOrigSha, kKfGsPatchedSha},
        {&st.sm, &a.smOrig, &a.smPatched, kKfSmOrigSha, kKfSmPatchedSha},
    };

    for (const Item& it : items) {
        if (it.info->state == ScriptState::Patched)
            continue;
        std::wstring werr;
        if (!KfWritable(it.info->path, en, werr)) {
            err = werr;
            return false;
        }
    }

    std::vector<const Item*> written;
    for (const Item& it : items) {
        if (it.info->state == ScriptState::Patched) {
            summary += Fmt(en ? L"%ls: already fixed, skipped.\r\n" : L"%ls：已是最新，未改动。\r\n",
                           KfScriptName(*it.info).c_str());
            continue;
        }
        std::wstring werr;
        if (!it.info->backupExists) {
            if (!WriteFileAtomic(it.info->backupPath, *it.orig, werr)) {
                err = werr;
                break;
            }
            if (!KfVerifyFile(it.info->backupPath, it.origSha)) {
                err = Fmt(en ? L"The backup of %ls failed verification, so nothing was changed."
                             : L"%ls 的备份写入后校验失败，未改动游戏脚本。",
                          KfScriptName(*it.info).c_str());
                break;
            }
        }
        written.push_back(&it);
        if (!WriteFileAtomic(it.info->path, *it.fixed, werr)) {
            err = werr;
            break;
        }
        if (!KfVerifyFile(it.info->path, it.fixedSha)) {
            err = Fmt(en ? L"%ls was written, but the verification failed."
                         : L"%ls 写入完成但校验未通过。",
                      KfScriptName(*it.info).c_str());
            break;
        }
        KfBumpTimestamp(dir, *it.info);
        summary += Fmt(en ? L"%ls: control fix written.\r\n" : L"%ls：已写入键位修复。\r\n",
                       KfScriptName(*it.info).c_str());
    }

    if (err.empty())
        return true;

    // Roll back everything written by this call.
    bool rollbackOk = true;
    for (size_t i = written.size(); i-- > 0;) {
        const Item* it = written[i];
        std::wstring rerr;
        if (!WriteFileAtomic(it->info->path, *it->orig, rerr) ||
            !KfVerifyFile(it->info->path, it->origSha)) {
            rollbackOk = false;
            continue;
        }
        KfBumpTimestamp(dir, *it->info);
    }
    err += rollbackOk
               ? KfText(en, L"\r\n\r\n脚本已回滚为原版，游戏文件未改变。",
                        L"\r\n\r\nScripts were rolled back; game files are unchanged.")
               : KfText(en, L"\r\n\r\n警告：脚本回滚未完全成功，请点击“全部还原”重试。",
                        L"\r\n\r\nWarning: the script rollback was incomplete. Click Restore "
                        L"All to retry.");
    return false;
}

// Restores both scripts. Missing/unknown scripts are never overwritten.
static bool KfPrecheckRestore(const std::wstring& dir, bool en, KeyFixStatus& st,
                              std::wstring& err)
{
    st = KfInspectStatus(dir);
    const ScriptInfo* items[] = {&st.gs, &st.sm};
    for (const ScriptInfo* s : items) {
        switch (s->state) {
        case ScriptState::Original:
            break;
        case ScriptState::Patched: {
            std::wstring werr;
            if (!KfWritable(s->path, en, werr)) {
                err = werr;
                return false;
            }
            break;
        }
        case ScriptState::Missing:
            err = Fmt(en ? L"%ls was not found, so the scripts cannot be restored automatically."
                         : L"未找到脚本文件 %ls，无法自动还原键位修复。",
                      KfScriptName(*s).c_str());
            return false;
        case ScriptState::Unknown:
            err = Fmt(en ? L"%ls does not match a known version, so it was left untouched."
                         : L"脚本 %ls 与已知版本不一致，未做任何改动。",
                      KfScriptName(*s).c_str());
            return false;
        default:
            err = s->error;
            return false;
        }
    }
    return true;
}

static bool KfRestore(const std::wstring& dir, bool en, std::wstring& summary, std::wstring& err)
{
    const KeyFixAssets& a = KfAssets();
    if (!a.ok) {
        err = en ? a.errorEn : a.errorZh;
        return false;
    }
    KeyFixStatus st = KfInspectStatus(dir);

    struct Item {
        const ScriptInfo* info;
        const std::vector<BYTE>* orig;
        const std::vector<BYTE>* fixed;
        const wchar_t* origSha;
        const wchar_t* fixedSha;
        std::vector<BYTE> backupData;
        bool useBackup = false;
    };
    Item items[] = {
        {&st.gs, &a.gsOrig, &a.gsPatched, kKfGsOrigSha, kKfGsPatchedSha, {}, false},
        {&st.sm, &a.smOrig, &a.smPatched, kKfSmOrigSha, kKfSmPatchedSha, {}, false},
    };

    for (Item& it : items) {
        switch (it.info->state) {
        case ScriptState::Original:
            break;
        case ScriptState::Patched: {
            std::wstring werr;
            if (!KfWritable(it.info->path, en, werr)) {
                err = werr;
                return false;
            }
            if (it.info->backupValid) {
                std::wstring rerr;
                std::vector<BYTE> b;
                if (ReadFileAll(it.info->backupPath, b, rerr) &&
                    Sha256Hex(b.data(), b.size(), werr) && werr == it.origSha) {
                    it.backupData = b;
                    it.useBackup = true;
                }
            }
            break;
        }
        case ScriptState::Missing:
            err = Fmt(en ? L"%ls was not found, so the scripts cannot be restored automatically."
                         : L"未找到脚本文件 %ls，无法自动还原键位修复。",
                      KfScriptName(*it.info).c_str());
            return false;
        case ScriptState::Unknown:
            err = Fmt(en ? L"%ls does not match a known version, so it was left untouched."
                         : L"脚本 %ls 与已知版本不一致，未做任何改动。",
                      KfScriptName(*it.info).c_str());
            return false;
        default:
            err = it.info->error;
            return false;
        }
    }

    for (Item& it : items) {
        if (it.info->state == ScriptState::Original) {
            summary += Fmt(en ? L"%ls: already original, skipped.\r\n"
                              : L"%ls：已是原版，未改动。\r\n",
                           KfScriptName(*it.info).c_str());
            continue;
        }
        const std::vector<BYTE>& target = it.useBackup ? it.backupData : *it.orig;
        std::wstring werr;
        if (!WriteFileAtomic(it.info->path, target, werr) ||
            !KfVerifyFile(it.info->path, it.origSha)) {
            err = werr.empty()
                      ? Fmt(en ? L"%ls could not be restored." : L"%ls 还原失败。",
                            KfScriptName(*it.info).c_str())
                      : werr;
            break;
        }
        KfBumpTimestamp(dir, *it.info);
        summary += Fmt(en ? L"%ls: restored to the original%s.\r\n"
                          : L"%ls：已还原为原版%s。\r\n",
                       KfScriptName(*it.info).c_str(),
                       it.useBackup ? KfText(en, L"（使用备份）", L" (from backup)").c_str()
                                    : KfText(en, L"（由内置原版重建）", L" (rebuilt from tool)")
                                          .c_str());
    }

    if (err.empty())
        return true;

    // Put the fixed scripts back so the folder never ends up half-restored.
    for (const Item& it : items) {
        if (it.info->state != ScriptState::Patched)
            continue;
        std::wstring rerr;
        WriteFileAtomic(it.info->path, *it.fixed, rerr);
        KfVerifyFile(it.info->path, it.fixedSha);
    }
    err += KfText(en, L"\r\n\r\n键位修复脚本已恢复原状，游戏文件未改变。",
                  L"\r\n\r\nScripts were put back; game files are unchanged.");
    return false;
}

// Removes the FSB_* values written by the control fix. Returns the count removed,
// or -1 with err set when the registry key exists but cannot be written.
static int KfRemoveSavedBindings(bool en, std::wstring& err)
{
    const wchar_t* sub = L"Software\\G5 Software\\Fair Strike";
    HKEY key = nullptr;
    LONG rc = RegOpenKeyExW(HKEY_CURRENT_USER, sub, 0, KEY_READ | KEY_WRITE, &key);
    if (rc == ERROR_FILE_NOT_FOUND || rc == ERROR_PATH_NOT_FOUND) {
        err.clear();
        return 0;
    }
    if (rc != ERROR_SUCCESS) {
        err = Fmt(en ? L"Cannot open HKCU\\%ls: %ls" : L"无法打开注册表键 HKCU\\%ls：%ls",
                  sub, Win32ErrorText((DWORD)rc).c_str());
        return -1;
    }

    std::vector<std::wstring> names;
    for (DWORD idx = 0;; ++idx) {
        wchar_t name[1024];
        DWORD cch = (DWORD)(sizeof(name) / sizeof(name[0]));
        LONG r = RegEnumValueW(key, idx, name, &cch, nullptr, nullptr, nullptr, nullptr);
        if (r == ERROR_NO_MORE_ITEMS)
            break;
        if (r == ERROR_MORE_DATA)
            continue;
        if (r != ERROR_SUCCESS)
            break;
        if (wcsncmp(name, L"FSB_", 4) == 0)
            names.push_back(name);
    }
    int removed = 0;
    for (const std::wstring& n : names) {
        if (RegDeleteValueW(key, n.c_str()) == ERROR_SUCCESS)
            ++removed;
    }
    RegCloseKey(key);
    err.clear();
    return removed;
}
