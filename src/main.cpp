// Fair Strike 16:9 / 16:10 wide-screen patch tool
// Single-file native Win32 GUI, byte-patches Engine.dll after SHA256 validation.
// Build: see build/build.ps1

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <tlhelp32.h>
#include <bcrypt.h>
#include <objbase.h>
#include <gdiplus.h>

#include "resource.h"

#include <string>
#include <vector>
#include <cstdarg>
#include <cstdio>
#include <cwchar>
#include <cstring>
#include <algorithm>

// ---------------------------------------------------------------- constants

static const unsigned long long kEngineSize = 2457600ULL;
static const unsigned long long kCodeOffset = 0x2B8B5ULL;
static const unsigned long long kConstOffset = 0x1CA068ULL;

static const BYTE kOrigCode[21] = {
    0xD9, 0x44, 0x24, 0x1C, 0xD8, 0x74, 0x24, 0x0C, 0xD8, 0x1D, 0x68,
    0xA0, 0x1C, 0x10, 0xDF, 0xE0, 0xF6, 0xC4, 0x44, 0x7A, 0x11};
static const BYTE kPatchCode[21] = {
    0x6B, 0xD1, 0x10, 0x6B, 0xC0, 0x09, 0x3B, 0xD0, 0x74, 0x0B, 0x6B,
    0x44, 0x24, 0x30, 0x0A, 0x3B, 0xD0, 0x74, 0x02, 0xEB, 0x11};
static const BYTE kConst075[4] = {0x00, 0x00, 0x40, 0x3F};

static const wchar_t* kShaOriginal =
    L"1712EEB509A1C6E7487D226447AFA611E1668C230A90B3255ACDFBC8ED0C87B1";
static const wchar_t* kShaPatched =
    L"F060231968917110D51121579DDF114FB5C1B9BDB24C7D69E3378A552995BF16";
static const wchar_t* kShaOld16x9 =
    L"B21E6932C92E27D5043407B9A0A4F5843527D9CE10C1995E18F22A25BE9043F4";

static const wchar_t* kBackupSuffix = L".bak_16x9_16x10";

static const bool kEnglish = false;

// ---------------------------------------------------------------- utilities

static std::wstring Fmt(const wchar_t* fmt, ...)
{
    wchar_t buf[4096];
    va_list ap;
    va_start(ap, fmt);
    int n = vswprintf(buf, 4096, fmt, ap);
    va_end(ap);
    if (n < 0)
        buf[0] = 0;
    return std::wstring(buf);
}

static std::wstring Trim(std::wstring s)
{
    while (!s.empty() && (s.back() == L' ' || s.back() == L'\t' || s.back() == L'\r' || s.back() == L'\n'))
        s.pop_back();
    size_t i = 0;
    while (i < s.size() && (s[i] == L' ' || s[i] == L'\t'))
        ++i;
    if (i)
        s.erase(0, i);
    while (s.size() > 3 && (s.back() == L'\\' || s.back() == L'/'))
        s.pop_back();
    return s;
}

static bool DirExists(const std::wstring& path)
{
    if (path.empty())
        return false;
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

static bool FileExists(const std::wstring& path)
{
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static std::wstring Join(const std::wstring& dir, const wchar_t* name)
{
    if (dir.empty())
        return name;
    wchar_t last = dir.back();
    if (last == L'\\' || last == L'/')
        return dir + name;
    return dir + L"\\" + name;
}

static std::wstring Win32ErrorText(DWORD code)
{
    wchar_t* buf = nullptr;
    DWORD n = FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                                 FORMAT_MESSAGE_IGNORE_INSERTS,
                             nullptr, code, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                             (LPWSTR)&buf, 0, nullptr);
    std::wstring s;
    if (n && buf) {
        s.assign(buf, n);
        while (!s.empty() && (s.back() == L'\r' || s.back() == L'\n' || s.back() == L' '))
            s.pop_back();
    } else {
        s = Fmt(L"错误码 %lu", (unsigned long)code);
    }
    if (buf)
        LocalFree(buf);
    return s;
}

static bool ReadFileAll(const std::wstring& path, std::vector<BYTE>& out, std::wstring& err)
{
    out.clear();
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        err = Fmt(L"无法读取 %ls：%ls", path.c_str(), Win32ErrorText(GetLastError()).c_str());
        return false;
    }
    LARGE_INTEGER size;
    if (!GetFileSizeEx(h, &size)) {
        err = Fmt(L"无法获取文件大小：%ls", Win32ErrorText(GetLastError()).c_str());
        CloseHandle(h);
        return false;
    }
    if (size.QuadPart < 0 || size.QuadPart > (128LL * 1024 * 1024)) {
        err = L"文件大小异常，已停止读取。";
        CloseHandle(h);
        return false;
    }
    out.resize((size_t)size.QuadPart);
    size_t done = 0;
    while (done < out.size()) {
        DWORD chunk = (DWORD)std::min<size_t>(out.size() - done, 1u << 20);
        DWORD got = 0;
        if (!ReadFile(h, out.data() + done, chunk, &got, nullptr) || got == 0) {
            err = Fmt(L"读取文件失败：%ls", Win32ErrorText(GetLastError()).c_str());
            CloseHandle(h);
            out.clear();
            return false;
        }
        done += got;
    }
    CloseHandle(h);
    return true;
}

static bool Sha256Hex(const void* data, size_t len, std::wstring& hex)
{
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    std::vector<BYTE> obj;
    bool ok = false;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0)
        return false;
    DWORD objLen = 0, cb = 0;
    if (BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH, (PUCHAR)&objLen, sizeof(objLen), &cb, 0) != 0)
        goto done;
    obj.resize(objLen);
    if (BCryptCreateHash(alg, &hash, obj.data(), objLen, nullptr, 0, 0) != 0)
        goto done;
    if (BCryptHashData(hash, (PUCHAR)data, (ULONG)len, 0) != 0)
        goto done;
    {
        BYTE digest[32] = {};
        if (BCryptFinishHash(hash, digest, sizeof(digest), 0) != 0)
            goto done;
        static const wchar_t* digits = L"0123456789ABCDEF";
        hex.clear();
        hex.reserve(64);
        for (BYTE b : digest) {
            hex.push_back(digits[b >> 4]);
            hex.push_back(digits[b & 0x0F]);
        }
        ok = true;
    }
done:
    if (hash)
        BCryptDestroyHash(hash);
    if (alg)
        BCryptCloseAlgorithmProvider(alg, 0);
    return ok;
}

static bool WriteFileAtomic(const std::wstring& target, const std::vector<BYTE>& data,
                            std::wstring& err)
{
    std::wstring tmp = target + L".fswp_tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        err = Fmt(L"无法创建临时文件：%ls", Win32ErrorText(GetLastError()).c_str());
        return false;
    }
    size_t done = 0;
    bool ok = true;
    while (done < data.size()) {
        DWORD chunk = (DWORD)std::min<size_t>(data.size() - done, 1u << 20);
        DWORD wrote = 0;
        if (!WriteFile(h, data.data() + done, chunk, &wrote, nullptr) || wrote == 0) {
            err = Fmt(L"写入文件失败：%ls", Win32ErrorText(GetLastError()).c_str());
            ok = false;
            break;
        }
        done += wrote;
    }
    if (ok && !FlushFileBuffers(h)) {
        err = Fmt(L"刷新文件缓冲失败：%ls", Win32ErrorText(GetLastError()).c_str());
        ok = false;
    }
    CloseHandle(h);
    if (!ok) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    if (ReplaceFileW(target.c_str(), tmp.c_str(), nullptr, REPLACEFILE_IGNORE_MERGE_ERRORS,
                     nullptr, nullptr)) {
        return true;
    }
    if (MoveFileExW(tmp.c_str(), target.c_str(),
                    MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        return true;
    }
    err = Fmt(L"替换目标文件失败：%ls", Win32ErrorText(GetLastError()).c_str());
    DeleteFileW(tmp.c_str());
    return false;
}

static bool IsProcessRunning(const wchar_t* exeName)
{
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return false;
    PROCESSENTRY32W pe = {};
    pe.dwSize = sizeof(pe);
    bool found = false;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, exeName) == 0) {
                found = true;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

static bool GameRunning()
{
#ifdef FSWP_TEST_NO_PROC_CHECK
    return false;
#else
    return IsProcessRunning(L"FS.exe");
#endif
}

static bool EnsureWritable(const std::wstring& path, std::wstring& err)
{
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        CloseHandle(h);
        return true;
    }
    DWORD e = GetLastError();
    if (e == ERROR_SHARING_VIOLATION || e == ERROR_LOCK_VIOLATION) {
        err = L"Engine.dll 正被其他程序占用（游戏可能仍在运行）。请关闭游戏后重试。";
    } else if (e == ERROR_ACCESS_DENIED) {
        err = L"没有写入权限。请尝试以管理员身份运行本工具，或检查游戏目录权限。";
    } else {
        err = Fmt(L"无法写入 Engine.dll：%ls", Win32ErrorText(e).c_str());
    }
    return false;
}

// ---------------------------------------------------------------- state

#include "keyfix.h"

enum class State { Missing, Error, Original, Patched, Old16x9, Unknown };

struct Info {
    State state = State::Missing;
    std::wstring dir;
    std::wstring dllPath;
    std::wstring exePath;
    std::wstring backupPath;
    unsigned long long size = 0;
    std::wstring sha;
    std::wstring error;
    bool backupExists = false;
    bool backupValid = false;
    std::wstring backupSha;
};

static const wchar_t* StateName(State s)
{
    switch (s) {
    case State::Original: return L"original";
    case State::Patched: return L"patched";
    case State::Old16x9: return L"old-16x9-only";
    case State::Unknown: return L"unknown";
    case State::Missing: return L"missing";
    default: return L"error";
    }
}

static Info Inspect(const std::wstring& dir)
{
    Info i;
    i.dir = Trim(dir);
    i.dllPath = Join(i.dir, L"Engine.dll");
    i.exePath = Join(i.dir, L"FS.exe");
    i.backupPath = i.dllPath + kBackupSuffix;

    if (!DirExists(i.dir)) {
        i.state = State::Error;
        i.error = L"所选目录不存在。";
        return i;
    }
    if (!FileExists(i.dllPath)) {
        i.state = State::Missing;
        i.error = L"所选目录中没有 Engine.dll。";
        return i;
    }

    std::vector<BYTE> data;
    std::wstring err;
    if (!ReadFileAll(i.dllPath, data, err)) {
        i.state = State::Error;
        i.error = err;
        return i;
    }
    i.size = (unsigned long long)data.size();
    if (!Sha256Hex(data.data(), data.size(), i.sha)) {
        i.state = State::Error;
        i.error = L"无法计算 Engine.dll 的 SHA256。";
        return i;
    }

    if (data.size() != kEngineSize)
        i.state = State::Unknown;
    else if (i.sha == kShaOriginal)
        i.state = State::Original;
    else if (i.sha == kShaPatched)
        i.state = State::Patched;
    else if (i.sha == kShaOld16x9)
        i.state = State::Old16x9;
    else
        i.state = State::Unknown;

    if (FileExists(i.backupPath)) {
        i.backupExists = true;
        std::vector<BYTE> b;
        std::wstring berr;
        if (ReadFileAll(i.backupPath, b, berr) && Sha256Hex(b.data(), b.size(), i.backupSha))
            i.backupValid = (i.backupSha == kShaOriginal);
    }
    return i;
}

// ---------------------------------------------------------------- operations

enum class OpKind { Failed, Patched, AlreadyPatched, Restored, AlreadyOriginal };

struct OpOutcome {
    OpKind kind = OpKind::Failed;
    std::wstring title;
    std::wstring detail;
    bool ok() const { return kind != OpKind::Failed; }
    bool changed() const { return kind == OpKind::Patched || kind == OpKind::Restored; }
};

static OpOutcome Fail(const std::wstring& title, const std::wstring& detail)
{
    OpOutcome o;
    o.kind = OpKind::Failed;
    o.title = title;
    o.detail = detail;
    return o;
}

static std::wstring CommonInfo(const Info& i)
{
    std::wstring s;
    s += L"游戏目录：" + i.dir + L"\r\n";
    s += Fmt(L"Engine.dll：%lu 字节\r\n", (unsigned long)i.size);
    s += L"SHA256：" + i.sha + L"\r\n";
    if (i.backupExists) {
        s += L"备份文件：" + i.backupPath;
        s += i.backupValid ? L"（已存在，校验通过）" : L"（已存在，但校验失败）";
    } else {
        s += L"备份文件：无";
    }
    s += L"\r\n";
    return s;
}

static OpOutcome ApplyPatch(const std::wstring& rawDir)
{
    if (GameRunning()) {
        return Fail(L"安装失败：游戏正在运行",
                    L"检测到 Fair Strike 正在运行（FS.exe）。\r\n"
                    L"请完全退出游戏后，再点击“下一步”。\r\n\r\n"
                    L"未修改任何文件。");
    }

    Info info = Inspect(rawDir);
    if (info.state == State::Missing) {
        return Fail(L"安装失败：未找到 Engine.dll",
                    L"所选目录中没有 Engine.dll。\r\n"
                    L"请选择 Fair Strike 游戏根目录（应包含 FS.exe 和 Engine.dll）。\r\n\r\n"
                    L"未修改任何文件。");
    }
    if (info.state == State::Error) {
        return Fail(L"安装失败：无法读取目标文件",
                    info.error + L"\r\n\r\n未修改任何文件。");
    }
    if (info.state == State::Old16x9) {
        return Fail(L"安装失败：检测到旧版补丁",
                    CommonInfo(info) +
                        L"\r\n该文件是旧版“仅 16:9”补丁（常量 0.5625），本工具只接受原版文件。\r\n"
                        L"请先在 Steam 中“验证游戏文件完整性”，或用原版备份还原后再试。\r\n\r\n"
                        L"未修改任何文件。");
    }
    if (info.state != State::Original && info.state != State::Patched) {
        return Fail(L"安装失败：目标文件不是原版",
                    CommonInfo(info) +
                        L"\r\nEngine.dll 与已知原版不一致，为避免损坏游戏，已停止操作。\r\n"
                        L"请在 Steam 中“验证游戏文件完整性”，或使用原版备份替换后再试。\r\n\r\n"
                        L"未修改任何文件。");
    }

    KeyFixStatus kf;
    std::wstring kfErr;
    if (!KfPrecheckInstall(info.dir, kEnglish, kf, kfErr)) {
        return Fail(L"安装失败：键位修复无法应用",
                    kfErr + L"\r\n\r\n未修改任何文件。");
    }

    bool enginePatched = info.state == State::Patched;
    std::vector<BYTE> engineOriginal;
    bool backupCreated = false;
    std::wstring err;

    if (!enginePatched) {
        std::vector<BYTE> data;
        if (!ReadFileAll(info.dllPath, data, err))
            return Fail(L"安装失败：无法读取 Engine.dll", err + L"\r\n\r\n未修改任何文件。");

        if (data.size() != kEngineSize ||
            memcmp(data.data() + (size_t)kCodeOffset, kOrigCode, sizeof(kOrigCode)) != 0 ||
            memcmp(data.data() + (size_t)kConstOffset, kConst075, sizeof(kConst075)) != 0) {
            return Fail(L"安装失败：字节校验未通过",
                        L"Engine.dll 关键位置的字节与预期原版不一致，已停止操作。\r\n"
                        L"请在 Steam 中“验证游戏文件完整性”后重试。\r\n\r\n"
                        L"未修改任何文件。");
        }
        engineOriginal = data;

        if (!EnsureWritable(info.dllPath, err))
            return Fail(L"安装失败：目标文件不可写", err + L"\r\n\r\n未修改任何文件。");

        if (info.backupExists) {
            if (!info.backupValid) {
                return Fail(L"安装失败：备份文件异常",
                            L"备份文件已存在，但内容不是原版 Engine.dll：\r\n" +
                                info.backupPath +
                                L"\r\n\r\n为避免覆盖有效备份，已停止操作，未修改任何文件。");
            }
        } else {
            std::wstring berr;
            if (!WriteFileAtomic(info.backupPath, data, berr)) {
                return Fail(L"安装失败：无法创建备份",
                            berr + L"\r\n\r\n未修改任何文件。");
            }
            std::vector<BYTE> check;
            std::wstring bsha;
            if (!ReadFileAll(info.backupPath, check, berr) ||
                !Sha256Hex(check.data(), check.size(), bsha) || bsha != kShaOriginal) {
                return Fail(L"安装失败：备份校验失败",
                            L"备份文件写入后校验未通过，已停止操作，未修改 Engine.dll。\r\n"
                            L"备份路径：" + info.backupPath);
            }
            backupCreated = true;
        }

        std::vector<BYTE> patched = data;
        memcpy(patched.data() + (size_t)kCodeOffset, kPatchCode, sizeof(kPatchCode));
        memcpy(patched.data() + (size_t)kConstOffset, kConst075, sizeof(kConst075));
        std::wstring newSha;
        if (!Sha256Hex(patched.data(), patched.size(), newSha) || newSha != kShaPatched) {
            return Fail(L"安装失败：补丁构建校验失败",
                        L"生成的补丁内容校验未通过，未修改 Engine.dll。\r\n"
                        L"请确认使用的是本工具发布版本。");
        }

        if (!WriteFileAtomic(info.dllPath, patched, err))
            return Fail(L"安装失败：写入 Engine.dll 失败", err);

        std::vector<BYTE> verify;
        std::wstring verifySha;
        if (!ReadFileAll(info.dllPath, verify, err) ||
            !Sha256Hex(verify.data(), verify.size(), verifySha) || verifySha != kShaPatched) {
            return Fail(L"安装失败：写入后校验失败",
                        L"Engine.dll 写入完成但校验未通过，请立即点击“还原原版”。\r\n"
                        L"备份文件：" + info.backupPath);
        }
    }

    std::wstring kfSummary;
    if (!KfInstall(info.dir, kEnglish, kf, kfSummary, kfErr)) {
        std::wstring rollback;
        if (!enginePatched) {
            std::wstring rerr;
            std::vector<BYTE> rb;
            std::wstring rsha;
            bool ok = WriteFileAtomic(info.dllPath, engineOriginal, rerr) &&
                      ReadFileAll(info.dllPath, rb, rerr) &&
                      Sha256Hex(rb.data(), rb.size(), rsha) && rsha == kShaOriginal;
            rollback = ok ? L"\r\n\r\nEngine.dll 已回滚为原版。"
                          : L"\r\n\r\n警告：Engine.dll 回滚失败，请点击“还原原版”。";
        }
        return Fail(L"安装失败：键位修复写入失败", kfErr + rollback);
    }

    OpOutcome o;
    o.kind = (enginePatched && kf.allPatched()) ? OpKind::AlreadyPatched : OpKind::Patched;
    o.title = enginePatched && kf.allPatched() ? L"宽屏补丁与键位修复均已安装"
                                               : L"宽屏补丁与键位修复已成功应用";
    o.detail = L"游戏目录：" + info.dir + L"\r\n\r\n" +
               (enginePatched ? L"Engine.dll：已是 16:9 / 16:10 宽屏补丁版本，未改动。\r\n"
                              : L"Engine.dll：已更新为支持 16:9 / 16:10 的版本。\r\n") +
               kfSummary + L"\r\n" + L"Engine 备份：" + info.backupPath +
               (info.backupExists ? (backupCreated ? L"" : L"（已存在）")
                                  : (backupCreated ? L"（本次已创建）" : L"（无）")) +
               L"\r\n\r\n" +
               (enginePatched ? L"" : L"Engine SHA256（补丁后）：" + std::wstring(kShaPatched) + L"\r\n") +
               L"键位保存方法：游戏内 Settings → Controls 修改键位后点击 Apply，\r\n"
               L"退出并重新启动游戏，键位会从注册表恢复。\r\n\r\n" +
               L"如需还原，点击“卸载补丁”即可。";
    return o;
}

static OpOutcome RestoreOriginal(const std::wstring& rawDir)
{
    if (GameRunning()) {
        return Fail(L"还原失败：游戏正在运行",
                    L"检测到 Fair Strike 正在运行（FS.exe）。\r\n"
                    L"请完全退出游戏后再还原。\r\n\r\n未修改任何文件。");
    }

    Info info = Inspect(rawDir);
    if (info.state == State::Missing || info.state == State::Error) {
        return Fail(L"还原失败：无法读取目标目录",
                    info.error + L"\r\n\r\n未修改任何文件。");
    }

    KeyFixStatus kf;
    std::wstring kfErr;
    if (!KfPrecheckRestore(info.dir, kEnglish, kf, kfErr)) {
        return Fail(L"还原失败：键位修复无法还原",
                    kfErr + L"\r\n\r\n未修改任何文件。");
    }

    bool engineRestored = false;
    bool reconstructed = false;
    std::wstring err;
    if (info.state != State::Original) {
        bool haveBackup = info.backupExists && info.backupValid;
        std::vector<BYTE> originalData;
        if (haveBackup) {
            if (!ReadFileAll(info.backupPath, originalData, err))
                return Fail(L"还原失败：无法读取备份", err + L"\r\n\r\n未修改任何文件。");
        } else if (info.state == State::Patched || info.state == State::Old16x9) {
            if (!ReadFileAll(info.dllPath, originalData, err))
                return Fail(L"还原失败：无法读取 Engine.dll",
                            err + L"\r\n\r\n未修改任何文件。");
            if (originalData.size() != kEngineSize) {
                return Fail(L"还原失败：文件大小异常",
                            L"Engine.dll 大小与已知版本不一致，无法重建原版。\r\n\r\n"
                            L"未修改任何文件。请使用 Steam 的“验证游戏文件完整性”。");
            }
            memcpy(originalData.data() + (size_t)kCodeOffset, kOrigCode, sizeof(kOrigCode));
            memcpy(originalData.data() + (size_t)kConstOffset, kConst075, sizeof(kConst075));
            std::wstring rebuiltSha;
            if (!Sha256Hex(originalData.data(), originalData.size(), rebuiltSha) ||
                rebuiltSha != kShaOriginal) {
                return Fail(L"还原失败：无法重建原版",
                            L"当前文件与已知补丁版本一致，但重建结果校验失败。\r\n\r\n"
                            L"未修改任何文件。请使用 Steam 的“验证游戏文件完整性”。");
            }
            reconstructed = true;
        } else {
            return Fail(L"还原失败：未找到备份",
                        L"未找到有效的原版备份文件：\r\n" + info.backupPath +
                            L"\r\n\r\n当前 Engine.dll 也不是已知的补丁版本，无法自动还原。\r\n"
                            L"请使用 Steam 的“验证游戏文件完整性”，或手动从原版备份还原。");
        }

        if (!EnsureWritable(info.dllPath, err))
            return Fail(L"还原失败：目标文件不可写", err + L"\r\n\r\n未修改任何文件。");

        if (!WriteFileAtomic(info.dllPath, originalData, err))
            return Fail(L"还原失败：写入 Engine.dll 失败", err);

        std::vector<BYTE> verify;
        std::wstring verifySha;
        if (!ReadFileAll(info.dllPath, verify, err) ||
            !Sha256Hex(verify.data(), verify.size(), verifySha) || verifySha != kShaOriginal) {
            return Fail(L"还原失败：写入后校验失败",
                        L"Engine.dll 写入完成但校验未通过。\r\n"
                        L"备份文件：" + info.backupPath);
        }
        engineRestored = true;
    }

    std::wstring kfSummary;
    if (!KfRestore(info.dir, kEnglish, kfSummary, kfErr)) {
        std::wstring note = engineRestored ? L"\r\n\r\nEngine.dll 已还原为原版。" : L"";
        return Fail(L"还原失败：键位修复无法还原", kfErr + note);
    }

    std::wstring regErr;
    int removed = KfRemoveSavedBindings(kEnglish, regErr);
    std::wstring regLine;
    if (removed < 0)
        regLine = L"清理保存的键位数据失败：" + regErr;
    else if (removed == 0)
        regLine = L"注册表中没有保存的键位数据。";
    else
        regLine = Fmt(L"已删除注册表中保存的键位数据（FSB_*）：%d 项。", removed);

    bool changed = engineRestored || kf.anyPatched();
    OpOutcome o;
    o.kind = changed ? OpKind::Restored : OpKind::AlreadyOriginal;
    o.title = changed ? L"已还原为原版" : L"当前已是原版";
    o.detail = L"游戏目录：" + info.dir + L"\r\n\r\n" +
               (engineRestored
                    ? (reconstructed
                           ? L"Engine.dll：未找到有效备份，已根据已知补丁版本重建原版并写回。\r\n"
                           : L"Engine.dll：已恢复为原始版本，宽屏补丁已移除。\r\n")
                    : L"Engine.dll：已是原版，未改动。\r\n") +
               kfSummary + regLine + L"\r\n\r\n" +
               (engineRestored ? L"Engine SHA256（当前）：" + std::wstring(kShaOriginal) + L"\r\n" : L"") +
               L"备份文件保留在原处，可再次安装补丁。";
    return o;
}

// ---------------------------------------------------------------- path detection

static std::wstring ExeDir()
{
    std::vector<wchar_t> buf(1024);
    for (;;) {
        DWORD n = GetModuleFileNameW(nullptr, buf.data(), (DWORD)buf.size());
        if (n == 0)
            return L"";
        if (n < buf.size() - 1)
            break;
        buf.resize(buf.size() * 2);
    }
    std::wstring p(buf.data());
    size_t pos = p.find_last_of(L"\\/");
    return pos == std::wstring::npos ? L"" : p.substr(0, pos);
}

static bool HasEngine(const std::wstring& dir)
{
    return !dir.empty() && FileExists(Join(dir, L"Engine.dll"));
}

static std::wstring ReadRegistryString(HKEY root, const wchar_t* sub, const wchar_t* name)
{
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, sub, 0, KEY_READ, &key) != ERROR_SUCCESS)
        return L"";
    wchar_t buf[2048];
    DWORD size = sizeof(buf);
    DWORD type = 0;
    std::wstring out;
    if (RegQueryValueExW(key, name, nullptr, &type, (LPBYTE)buf, &size) == ERROR_SUCCESS &&
        (type == REG_SZ || type == REG_EXPAND_SZ)) {
        buf[(size / sizeof(wchar_t)) < 2048 ? (size / sizeof(wchar_t)) : 2047] = 0;
        if (type == REG_EXPAND_SZ) {
            wchar_t expanded[2048];
            DWORD n = ExpandEnvironmentStringsW(buf, expanded, 2048);
            out = (n > 0 && n <= 2048) ? expanded : buf;
        } else {
            out = buf;
        }
    }
    RegCloseKey(key);
    return out;
}

static std::wstring Utf8ToWide(const std::string& s)
{
    if (s.empty())
        return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
    return w;
}

static std::string WideToUtf8(const std::wstring& s)
{
    if (s.empty())
        return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string a(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), &a[0], n, nullptr, nullptr);
    return a;
}

static void CollectVdfPaths(const std::wstring& vdfPath, std::vector<std::wstring>& out)
{
    std::vector<BYTE> raw;
    std::wstring err;
    if (!ReadFileAll(vdfPath, raw, err) || raw.empty())
        return;
    std::string s((const char*)raw.data(), raw.size());
    const std::string key = "\"path\"";
    size_t pos = 0;
    while ((pos = s.find(key, pos)) != std::string::npos) {
        pos += key.size();
        size_t q1 = s.find('"', pos);
        if (q1 == std::string::npos)
            break;
        size_t q2 = s.find('"', q1 + 1);
        if (q2 == std::string::npos)
            break;
        std::string val = s.substr(q1 + 1, q2 - q1 - 1);
        std::string unescaped;
        for (size_t i = 0; i < val.size(); ++i) {
            if (val[i] == '\\' && i + 1 < val.size() && val[i + 1] == '\\')
                ++i;
            unescaped.push_back(val[i]);
        }
        out.push_back(Utf8ToWide(unescaped));
        pos = q2 + 1;
    }
}

static std::wstring DetectGameDir()
{
    std::vector<std::wstring> candidates;
    std::wstring exe = ExeDir();
    if (!exe.empty()) {
        candidates.push_back(exe);
        candidates.push_back(Join(exe, L"Fair Strike"));
    }

    std::wstring steam = ReadRegistryString(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath");
    if (steam.empty())
        steam = ReadRegistryString(HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Valve\\Steam", L"InstallPath");
    if (!steam.empty()) {
        candidates.push_back(Join(steam, L"steamapps\\common\\Fair Strike"));
        std::vector<std::wstring> libs;
        CollectVdfPaths(Join(steam, L"steamapps\\libraryfolders.vdf"), libs);
        for (const auto& lib : libs)
            candidates.push_back(Join(lib, L"steamapps\\common\\Fair Strike"));
    }
    candidates.push_back(L"C:\\Program Files (x86)\\Steam\\steamapps\\common\\Fair Strike");
    candidates.push_back(L"C:\\Program Files\\Steam\\steamapps\\common\\Fair Strike");
    candidates.push_back(L"D:\\SteamLibrary\\steamapps\\common\\Fair Strike");
    candidates.push_back(L"E:\\SteamLibrary\\steamapps\\common\\Fair Strike");

    for (const auto& c : candidates) {
        if (HasEngine(c))
            return c;
    }
    return L"";
}

// ---------------------------------------------------------------- CLI

static HANDLE g_cliOut = INVALID_HANDLE_VALUE;
static std::wstring g_cliLog;

static void CliInit()
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    bool usable = h && h != INVALID_HANDLE_VALUE && GetFileType(h) != FILE_TYPE_UNKNOWN;
    if (!usable) {
        if (AttachConsole(ATTACH_PARENT_PROCESS))
            h = GetStdHandle(STD_OUTPUT_HANDLE);
    }
    g_cliOut = h;
}

static void CliWrite(const std::wstring& s)
{
    std::string utf8 = WideToUtf8(s);
    if (g_cliOut && g_cliOut != INVALID_HANDLE_VALUE) {
        DWORD wrote = 0;
        WriteFile(g_cliOut, utf8.data(), (DWORD)utf8.size(), &wrote, nullptr);
    } else {
        OutputDebugStringW(s.c_str());
    }
}

static void CliPrint(const std::wstring& s)
{
    CliWrite(s + L"\r\n");
}

static void CliLogLine(const std::wstring& s)
{
    if (!g_cliLog.empty()) {
        std::string utf8 = WideToUtf8(s + L"\r\n");
        HANDLE h = CreateFileW(g_cliLog.c_str(), FILE_APPEND_DATA,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h != INVALID_HANDLE_VALUE) {
            DWORD wrote = 0;
            WriteFile(h, utf8.data(), (DWORD)utf8.size(), &wrote, nullptr);
            CloseHandle(h);
        }
    }
}

static void CliEmit(const std::wstring& s)
{
    CliPrint(s);
    CliLogLine(s);
}

static const wchar_t* OverallStateName(const Info& i, const KeyFixStatus& kf)
{
    bool engineBad = i.state == State::Missing || i.state == State::Error;
    bool scriptBad = kf.gs.state == ScriptState::Missing || kf.sm.state == ScriptState::Missing ||
                     kf.gs.state == ScriptState::Error || kf.sm.state == ScriptState::Error;
    if (engineBad || scriptBad)
        return (i.state == State::Error || kf.gs.state == ScriptState::Error ||
                kf.sm.state == ScriptState::Error)
                   ? L"error"
                   : L"missing";
    if (i.state == State::Old16x9)
        return L"old-16x9-only";
    if (i.state == State::Unknown || kf.gs.state == ScriptState::Unknown ||
        kf.sm.state == ScriptState::Unknown)
        return L"unknown";
    bool enginePatched = i.state == State::Patched;
    if (enginePatched && kf.allPatched())
        return L"patched";
    if (enginePatched && !kf.anyPatched())
        return L"wide-screen-only";
    if (!enginePatched && kf.allPatched())
        return L"keyfix-only";
    if (enginePatched || kf.anyPatched())
        return L"partial";
    return L"original";
}

static void CliEmitOutcome(const OpOutcome& o)
{
    CliEmit(Fmt(L"RESULT=%ls", o.ok() ? L"OK" : L"FAIL"));
    CliEmit(Fmt(L"MESSAGE=%ls", o.title.c_str()));
    size_t start = 0;
    const std::wstring& line = o.detail;
    while (start < line.size()) {
        size_t nl = line.find(L'\n', start);
        std::wstring part =
            line.substr(start, nl == std::wstring::npos ? std::wstring::npos : nl - start);
        if (!part.empty() && part.back() == L'\r')
            part.pop_back();
        CliEmit(L"DETAIL=" + part);
        if (nl == std::wstring::npos)
            break;
        start = nl + 1;
    }
}


static int CliMain(int argc, wchar_t** argv)
{
    CliInit();
    if (!g_cliLog.empty())
        DeleteFileW(g_cliLog.c_str());

    if (argc < 2) {
        CliPrint(L"用法: FairStrikeWidePatch.exe --check|--patch|--restore <游戏目录> [--log <日志>]");
        return 2;
    }
    std::wstring action = argv[1];
    std::wstring dir;
    for (int i = 2; i < argc; ++i) {
        std::wstring a = argv[i];
        if (a == L"--log" && i + 1 < argc)
            g_cliLog = argv[++i];
        else if (dir.empty())
            dir = a;
    }
    if (dir.empty()) {
        CliEmit(L"RESULT=FAIL");
        CliEmit(L"MESSAGE=缺少游戏目录参数");
        return 2;
    }
    dir = Trim(dir);
    CliEmit(Fmt(L"ACTION=%ls", action.c_str()));
    CliEmit(Fmt(L"DIR=%ls", dir.c_str()));

    if (action == L"--check") {
        Info i = Inspect(dir);
        KeyFixStatus kf = KfInspectStatus(dir);
        CliEmit(Fmt(L"STATE=%ls", StateName(i.state)));
        CliEmit(Fmt(L"ENGINE_STATE=%ls", StateName(i.state)));
        CliEmit(Fmt(L"SIZE=%lu", (unsigned long)i.size));
        CliEmit(Fmt(L"SHA256=%ls", i.sha.c_str()));
        CliEmit(Fmt(L"BACKUP=%ls",
                    !i.backupExists ? L"absent" : (i.backupValid ? L"valid" : L"invalid")));
        CliEmit(Fmt(L"GAMESETTINGS_STATE=%ls", ScriptStateName(kf.gs.state)));
        CliEmit(Fmt(L"GAMESETTINGS_BACKUP=%ls", !kf.gs.backupExists
                                                    ? L"absent"
                                                    : (kf.gs.backupValid ? L"valid" : L"invalid")));
        CliEmit(Fmt(L"SETTINGSMENU_STATE=%ls", ScriptStateName(kf.sm.state)));
        CliEmit(Fmt(L"SETTINGSMENU_BACKUP=%ls", !kf.sm.backupExists
                                                    ? L"absent"
                                                    : (kf.sm.backupValid ? L"valid" : L"invalid")));
        CliEmit(Fmt(L"OVERALL=%ls", OverallStateName(i, kf)));
        if (i.state == State::Missing || i.state == State::Error) {
            CliEmit(Fmt(L"MESSAGE=%ls", i.error.c_str()));
            CliEmit(L"RESULT=FAIL");
            return 1;
        }
        CliEmit(L"RESULT=OK");
        return 0;
    }

    if (action == L"--patch") {
        OpOutcome o = ApplyPatch(dir);
        CliEmitOutcome(o);
        Info i = Inspect(dir);
        KeyFixStatus kf = KfInspectStatus(dir);
        CliEmit(Fmt(L"STATE=%ls", StateName(i.state)));
        CliEmit(Fmt(L"GAMESETTINGS_STATE=%ls", ScriptStateName(kf.gs.state)));
        CliEmit(Fmt(L"SETTINGSMENU_STATE=%ls", ScriptStateName(kf.sm.state)));
        CliEmit(Fmt(L"OVERALL=%ls", OverallStateName(i, kf)));
        CliEmit(Fmt(L"SHA256=%ls", i.sha.c_str()));
        return o.ok() ? 0 : 1;
    }

    if (action == L"--restore") {
        OpOutcome o = RestoreOriginal(dir);
        CliEmitOutcome(o);
        Info i = Inspect(dir);
        KeyFixStatus kf = KfInspectStatus(dir);
        CliEmit(Fmt(L"STATE=%ls", StateName(i.state)));
        CliEmit(Fmt(L"GAMESETTINGS_STATE=%ls", ScriptStateName(kf.gs.state)));
        CliEmit(Fmt(L"SETTINGSMENU_STATE=%ls", ScriptStateName(kf.sm.state)));
        CliEmit(Fmt(L"OVERALL=%ls", OverallStateName(i, kf)));
        CliEmit(Fmt(L"SHA256=%ls", i.sha.c_str()));
        return o.ok() ? 0 : 1;
    }

    CliEmit(L"RESULT=FAIL");
    CliEmit(L"MESSAGE=未知操作");
    return 2;
}

// ---------------------------------------------------------------- GUI

#ifndef FSWP_CONSOLE

enum : int {
    IDC_PATH = 1001,
    IDC_BROWSE,
    IDC_LOG,
    IDC_INSTALL,
    IDC_UNINSTALL,
};

static const int kBaseW = 640;
static const int kBaseH = 480;
static const DWORD kStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX |
                            WS_CLIPCHILDREN;
static const DWORD kExStyle = WS_EX_APPWINDOW;
static const wchar_t* kAppTitle = L"《空中打击：反恐战队》 宽屏补丁 + 键位修复";

static HWND g_hwnd = nullptr;
static HWND g_hTitle = nullptr;
static HWND g_hLabel1 = nullptr;
static HWND g_hLabel2 = nullptr;
static HWND g_hPath = nullptr;
static HWND g_hBrowse = nullptr;
static HWND g_hLog = nullptr;
static HWND g_hInstall = nullptr;
static HWND g_hUninstall = nullptr;

static HFONT g_fontTitle = nullptr;
static HFONT g_fontUi = nullptr;
static HBRUSH g_whiteBrush = nullptr;

static double g_scale = 1.0;
static UINT g_dpi = 96;
static std::wstring g_dir;
static bool g_busy = false;

static Gdiplus::Image* g_cover = nullptr;
static IStream* g_coverStream = nullptr;

static int RoundI(double v)
{
    return (int)(v >= 0 ? v + 0.5 : v - 0.5);
}

static int S(int v)
{
    return RoundI((double)v * g_scale);
}

typedef UINT(WINAPI* GetDpiForWindowFn)(HWND);
typedef BOOL(WINAPI* AdjustWindowRectExForDpiFn)(LPRECT, DWORD, BOOL, DWORD, UINT);
typedef BOOL(WINAPI* SystemParametersInfoForDpiFn)(UINT, UINT, PVOID, UINT, UINT);

static UINT WindowDpi(HWND hwnd)
{
    static GetDpiForWindowFn fn = (GetDpiForWindowFn)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
    if (fn) {
        UINT d = fn(hwnd);
        if (d)
            return d;
    }
    HDC dc = GetDC(hwnd);
    int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSY) : 96;
    if (dc)
        ReleaseDC(hwnd, dc);
    return dpi > 0 ? (UINT)dpi : 96;
}

static void AdjustWindowForDpi(RECT* rc, UINT dpi)
{
    static AdjustWindowRectExForDpiFn fn = (AdjustWindowRectExForDpiFn)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "AdjustWindowRectExForDpi");
    if (fn)
        fn(rc, kStyle, FALSE, kExStyle, dpi);
    else
        AdjustWindowRectEx(rc, kStyle, FALSE, kExStyle);
}

static void FrameSize(UINT dpi, int* fw, int* fh)
{
    RECT r = {0, 0, 0, 0};
    AdjustWindowForDpi(&r, dpi);
    *fw = r.right - r.left;
    *fh = r.bottom - r.top;
}

static double ComputeScale(UINT dpi, HMONITOR mon)
{
    double s = dpi ? (double)dpi / 96.0 : 1.0;
    int fw = 0, fh = 0;
    FrameSize(dpi ? dpi : 96, &fw, &fh);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    HMONITOR m = mon ? mon : MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST);
    if (m && GetMonitorInfoW(m, &mi)) {
        double aw = (double)(mi.rcWork.right - mi.rcWork.left);
        double ah = (double)(mi.rcWork.bottom - mi.rcWork.top);
        double fitW = (aw - fw - 16.0) / kBaseW;
        double fitH = (ah - fh - 16.0) / kBaseH;
        double fit = std::min(fitW, fitH);
        if (s > fit)
            s = fit;
    }
    if (s < 0.75)
        s = 0.75;
    return s;
}

static HFONT MakeSystemFont(UINT dpi, bool bold, int heightPercent)
{
    NONCLIENTMETRICSW ncm = {};
    ncm.cbSize = sizeof(ncm);
    BOOL ok = FALSE;
    static SystemParametersInfoForDpiFn fn = (SystemParametersInfoForDpiFn)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SystemParametersInfoForDpi");
    if (fn)
        ok = fn(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, dpi);
    else
        ok = SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);

    LOGFONTW lf = {};
    if (ok) {
        lf = ncm.lfMessageFont;
    } else {
        lf.lfHeight = -MulDiv(9, (int)dpi, 72);
        lf.lfCharSet = DEFAULT_CHARSET;
        wcscpy_s(lf.lfFaceName, L"Segoe UI");
    }
    if (bold)
        lf.lfWeight = FW_BOLD;
    lf.lfQuality = CLEARTYPE_QUALITY;
    lf.lfHeight = MulDiv(lf.lfHeight, heightPercent, 100);
    return CreateFontIndirectW(&lf);
}

static void DestroyFonts()
{
    if (g_fontTitle)
        DeleteObject(g_fontTitle);
    if (g_fontUi)
        DeleteObject(g_fontUi);
    g_fontTitle = g_fontUi = nullptr;
}

static void ApplyFonts()
{
    SendMessageW(g_hTitle, WM_SETFONT, (WPARAM)g_fontTitle, TRUE);
    SendMessageW(g_hLabel1, WM_SETFONT, (WPARAM)g_fontUi, TRUE);
    SendMessageW(g_hLabel2, WM_SETFONT, (WPARAM)g_fontUi, TRUE);
    SendMessageW(g_hPath, WM_SETFONT, (WPARAM)g_fontUi, TRUE);
    SendMessageW(g_hBrowse, WM_SETFONT, (WPARAM)g_fontUi, TRUE);
    SendMessageW(g_hLog, WM_SETFONT, (WPARAM)g_fontUi, TRUE);
    SendMessageW(g_hInstall, WM_SETFONT, (WPARAM)g_fontUi, TRUE);
    SendMessageW(g_hUninstall, WM_SETFONT, (WPARAM)g_fontUi, TRUE);
}

static std::wstring StateText(const Info& i)
{
    std::wstring s;
    switch (i.state) {
    case State::Original:
        s = L"Engine.dll：原版，可以安装补丁。";
        break;
    case State::Patched:
        s = L"Engine.dll：已安装 16:9 / 16:10 宽屏补丁。";
        break;
    case State::Old16x9:
        s = L"Engine.dll：检测到旧版“仅 16:9”补丁，建议先还原再安装。";
        break;
    case State::Unknown:
        s = L"Engine.dll：与已知版本不一致，操作已停止。";
        break;
    case State::Missing:
        s = L"目录中没有 Engine.dll。";
        break;
    case State::Error:
        s = i.error.empty() ? L"无法读取 Engine.dll。" : i.error;
        break;
    }
    if (i.state != State::Missing && i.state != State::Error && !i.dir.empty())
        s += L"\r\n" + KfStatusText(KfInspectStatus(i.dir), kEnglish);
    return s;
}

static void AppendLogText(const std::wstring& s)
{
    if (!g_hLog)
        return;
    std::wstring t;
    for (size_t i = 0; i < s.size(); ++i) {
        wchar_t c = s[i];
        if (c == L'\n' && (i == 0 || s[i - 1] != L'\r'))
            t += L"\r\n";
        else
            t.push_back(c);
    }
    if (!t.empty() && t.back() != L'\n')
        t += L"\r\n";
    int len = GetWindowTextLengthW(g_hLog);
    SendMessageW(g_hLog, EM_SETSEL, (WPARAM)len, (LPARAM)len);
    SendMessageW(g_hLog, EM_REPLACESEL, FALSE, (LPARAM)t.c_str());
    SendMessageW(g_hLog, EM_SCROLLCARET, 0, 0);
}

static void LogStamp(const std::wstring& s)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    AppendLogText(Fmt(L"[%02d:%02d:%02d] ", st.wHour, st.wMinute, st.wSecond) + s);
}

static std::wstring ShortHash(const std::wstring& h)
{
    if (h.size() <= 28)
        return h;
    return h.substr(0, 16) + L"\u2026" + h.substr(h.size() - 8);
}

static bool IsHexChar(wchar_t c)
{
    return (c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f') || (c >= L'A' && c <= L'F');
}

static std::wstring ShortenHashes(const std::wstring& s)
{
    std::wstring out;
    size_t i = 0;
    while (i < s.size()) {
        if (IsHexChar(s[i])) {
            size_t j = i;
            while (j < s.size() && IsHexChar(s[j]))
                ++j;
            if (j - i >= 32)
                out += ShortHash(s.substr(i, j - i));
            else
                out.append(s, i, j - i);
            i = j;
        } else {
            out.push_back(s[i]);
            ++i;
        }
    }
    return out;
}

static void LogIndented(const std::wstring& text)
{
    size_t start = 0;
    while (start <= text.size()) {
        size_t nl = text.find(L'\n', start);
        std::wstring line =
            text.substr(start, nl == std::wstring::npos ? std::wstring::npos : nl - start);
        if (!line.empty() && line.back() == L'\r')
            line.pop_back();
        if (!line.empty())
            AppendLogText(L"    " + ShortenHashes(line));
        if (nl == std::wstring::npos)
            break;
        start = nl + 1;
    }
}

static void LogOutcome(const OpOutcome& o)
{
    LogStamp(o.title);
    LogIndented(o.detail);
    AppendLogText(L"");
}

static void ReadDirFromEdit()
{
    wchar_t buf[4096] = {};
    GetWindowTextW(g_hPath, buf, 4095);
    g_dir = Trim(buf);
}

static void RefreshState(bool logInfo)
{
    ReadDirFromEdit();
    if (g_dir.empty()) {
        if (logInfo)
            LogStamp(L"未选择游戏目录。");
        return;
    }
    Info i = Inspect(g_dir);
    if (logInfo) {
        LogStamp(L"游戏目录：" + g_dir);
        LogStamp(L"当前状态：");
        LogIndented(StateText(i));
        if (!i.sha.empty())
            AppendLogText(L"    Engine SHA256：" + ShortHash(i.sha));
        if (i.backupExists)
            AppendLogText(L"    Engine 备份：" + i.backupPath +
                          (i.backupValid ? L"（校验通过）" : L"（校验失败）"));
        LogIndented(KfStatusDetail(KfInspectStatus(g_dir), kEnglish));
    }
}

static void StartupLog()
{
    LogStamp(L"Fair Strike 宽屏补丁 + 键位修复工具已启动。");
    LogStamp(L"宽屏：支持 16:9 与 16:10；21:9、4:3 仍被过滤。");
    LogStamp(L"键位：在游戏内改键并点击 Apply 后，重启不再丢失。");
    if (g_dir.empty())
        LogStamp(L"未自动检测到游戏目录，请点击“浏览...”选择。");
    else
        RefreshState(true);
}

static void SetBusy(bool busy)
{
    g_busy = busy;
    EnableWindow(g_hInstall, !busy);
    EnableWindow(g_hUninstall, !busy);
    EnableWindow(g_hBrowse, !busy);
    SetCursor(LoadCursorW(nullptr, busy ? IDC_WAIT : IDC_ARROW));
}

static void BrowseFolder()
{
    IFileOpenDialog* dlg = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&dlg));
    if (FAILED(hr) || !dlg) {
        MessageBoxW(g_hwnd, L"无法打开文件夹选择对话框。", kAppTitle,
                    MB_OK | MB_ICONERROR);
        return;
    }
    DWORD opts = 0;
    dlg->GetOptions(&opts);
    dlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
    ReadDirFromEdit();
    if (!g_dir.empty()) {
        IShellItem* folder = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(g_dir.c_str(), nullptr, IID_PPV_ARGS(&folder)))) {
            dlg->SetFolder(folder);
            folder->Release();
        }
    }
    if (SUCCEEDED(dlg->Show(g_hwnd))) {
        IShellItem* item = nullptr;
        if (SUCCEEDED(dlg->GetResult(&item))) {
            PWSTR path = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
                g_dir = path;
                SetWindowTextW(g_hPath, g_dir.c_str());
                LogStamp(L"已选择游戏目录：" + g_dir);
                RefreshState(true);
                CoTaskMemFree(path);
            }
            item->Release();
        }
    }
    dlg->Release();
}

static void OnInstall()
{
    if (g_busy)
        return;
    ReadDirFromEdit();
    if (g_dir.empty()) {
        LogStamp(L"请先选择游戏根目录。");
        MessageBoxW(g_hwnd, L"请先选择 Fair Strike 游戏根目录。", kAppTitle,
                    MB_OK | MB_ICONWARNING);
        return;
    }
    if (!DirExists(g_dir)) {
        LogStamp(L"目录不存在：" + g_dir);
        MessageBoxW(g_hwnd, L"所选目录不存在，请重新选择。", kAppTitle,
                    MB_OK | MB_ICONWARNING);
        return;
    }
    SetBusy(true);
    LogStamp(L"开始安装宽屏补丁与键位修复...");
    OpOutcome o = ApplyPatch(g_dir);
    LogOutcome(o);
    RefreshState(false);
    LogStamp(L"当前状态：" + StateText(Inspect(g_dir)));
    SetBusy(false);
    MessageBoxW(g_hwnd, o.title.c_str(), kAppTitle,
                MB_OK | (o.ok() ? MB_ICONINFORMATION : MB_ICONERROR) | MB_SETFOREGROUND);
}

static void OnUninstall()
{
    if (g_busy)
        return;
    ReadDirFromEdit();
    if (g_dir.empty()) {
        LogStamp(L"请先选择游戏根目录。");
        MessageBoxW(g_hwnd, L"请先选择 Fair Strike 游戏根目录。", kAppTitle,
                    MB_OK | MB_ICONWARNING);
        return;
    }
    if (!DirExists(g_dir)) {
        LogStamp(L"目录不存在：" + g_dir);
        MessageBoxW(g_hwnd, L"所选目录不存在，请重新选择。", kAppTitle,
                    MB_OK | MB_ICONWARNING);
        return;
    }
    SetBusy(true);
    LogStamp(L"开始卸载补丁与键位修复...");
    OpOutcome o = RestoreOriginal(g_dir);
    LogOutcome(o);
    RefreshState(false);
    LogStamp(L"当前状态：" + StateText(Inspect(g_dir)));
    SetBusy(false);
    MessageBoxW(g_hwnd, o.title.c_str(), kAppTitle,
                MB_OK | (o.ok() ? MB_ICONINFORMATION : MB_ICONERROR) | MB_SETFOREGROUND);
}

static void CreateControls(HWND hwnd)
{
    HINSTANCE inst = (HINSTANCE)GetWindowLongPtrW(hwnd, GWLP_HINSTANCE);
    if (!g_whiteBrush)
        g_whiteBrush = CreateSolidBrush(RGB(255, 255, 255));

    g_hTitle = CreateWindowExW(0, L"STATIC", L"《空中打击：反恐战队》 宽屏补丁 + 键位修复",
                               WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hwnd, nullptr,
                               inst, nullptr);
    g_hLabel1 = CreateWindowExW(0, L"STATIC", L"游戏根目录",
                                WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hwnd, nullptr,
                                inst, nullptr);
    g_hLabel2 = CreateWindowExW(0, L"STATIC", L"运行日志",
                                WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 10, 10, hwnd, nullptr,
                                inst, nullptr);

    g_hPath = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                              WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, 0, 0, 10,
                              10, hwnd, (HMENU)IDC_PATH, inst, nullptr);
    g_hBrowse = CreateWindowExW(0, L"BUTTON", L"浏览...",
                                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, 0, 0, 10,
                                10, hwnd, (HMENU)IDC_BROWSE, inst, nullptr);

    g_hLog = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_MULTILINE | ES_READONLY |
                                 ES_AUTOVSCROLL | WS_VSCROLL,
                             0, 0, 10, 10, hwnd, (HMENU)IDC_LOG, inst, nullptr);

    g_hUninstall = CreateWindowExW(0, L"BUTTON", L"卸载补丁",
                                   WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON, 0, 0,
                                   10, 10, hwnd, (HMENU)IDC_UNINSTALL, inst, nullptr);
    g_hInstall = CreateWindowExW(0, L"BUTTON", L"安装补丁",
                                 WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 0, 0,
                                 10, 10, hwnd, (HMENU)IDC_INSTALL, inst, nullptr);
}

static void ApplyLayout(UINT dpi, HMONITOR mon)
{
    g_dpi = dpi ? dpi : 96;
    g_scale = ComputeScale(g_dpi, mon);

    DestroyFonts();
    int fontDpi = RoundI(96.0 * g_scale);
    g_fontUi = MakeSystemFont((UINT)fontDpi, false, 100);
    g_fontTitle = MakeSystemFont((UINT)fontDpi, true, 185);
    ApplyFonts();

    MoveWindow(g_hTitle, S(19), S(26), S(600), S(30), FALSE);
    MoveWindow(g_hLabel1, S(304), S(80), S(150), S(18), FALSE);
    MoveWindow(g_hPath, S(304), S(105), S(232), S(20), FALSE);
    MoveWindow(g_hBrowse, S(544), S(105), S(63), S(20), FALSE);
    MoveWindow(g_hLabel2, S(304), S(136), S(150), S(18), FALSE);
    MoveWindow(g_hLog, S(304), S(157), S(304), S(251), FALSE);
    MoveWindow(g_hUninstall, S(447), S(427), S(73), S(24), FALSE);
    MoveWindow(g_hInstall, S(535), S(427), S(73), S(24), FALSE);
    SendMessageW(g_hLog, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                 MAKELPARAM(S(6), S(6)));

    int cw = S(kBaseW);
    int ch = S(kBaseH);
    RECT wr = {0, 0, cw, ch};
    AdjustWindowForDpi(&wr, g_dpi);
    int ww = wr.right - wr.left;
    int wh = wr.bottom - wr.top;
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    HMONITOR m = mon ? mon : MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST);
    int x = 0, y = 0;
    if (m && GetMonitorInfoW(m, &mi)) {
        x = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - ww) / 2;
        y = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - wh) / 2;
    }
    SetWindowPos(g_hwnd, nullptr, x, y, ww, wh, SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(g_hwnd, nullptr, TRUE);
}

static void LoadCover(HINSTANCE inst)
{
    HRSRC res = FindResourceW(inst, MAKEINTRESOURCEW(IDR_COVER), RT_RCDATA);
    if (!res)
        return;
    DWORD size = SizeofResource(inst, res);
    HGLOBAL mem = LoadResource(inst, res);
    void* data = mem ? LockResource(mem) : nullptr;
    if (!data || !size)
        return;
    g_coverStream = SHCreateMemStream((const BYTE*)data, size);
    if (g_coverStream)
        g_cover = Gdiplus::Image::FromStream(g_coverStream, FALSE);
}

static void FreeCover()
{
    delete g_cover;
    g_cover = nullptr;
    if (g_coverStream) {
        g_coverStream->Release();
        g_coverStream = nullptr;
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_CREATE: {
        g_hwnd = hwnd;
        CreateControls(hwnd);
        g_dir = DetectGameDir();
        SetWindowTextW(g_hPath, g_dir.c_str());
        ApplyLayout(WindowDpi(hwnd), MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST));
        StartupLog();
        return 0;
    }

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDC_BROWSE:
            BrowseFolder();
            return 0;
        case IDC_INSTALL:
            OnInstall();
            return 0;
        case IDC_UNINSTALL:
            OnUninstall();
            return 0;
        case IDC_PATH:
            if (HIWORD(wp) == EN_KILLFOCUS && !g_busy)
                RefreshState(true);
            return 0;
        }
        break;

    case WM_CTLCOLOREDIT:
        if ((HWND)lp == g_hPath) {
            HDC hdc = (HDC)wp;
            SetTextColor(hdc, RGB(32, 32, 32));
            SetBkColor(hdc, RGB(255, 255, 255));
            return (LRESULT)g_whiteBrush;
        }
        break;

    case WM_CTLCOLORSTATIC:
        if ((HWND)lp == g_hLog) {
            HDC hdc = (HDC)wp;
            SetTextColor(hdc, RGB(32, 32, 32));
            SetBkColor(hdc, RGB(255, 255, 255));
            return (LRESULT)g_whiteBrush;
        }
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        if (g_cover) {
            Gdiplus::Graphics g(hdc);
            g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
            g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
            g.DrawImage(g_cover, S(19), S(82), S(250), S(378));
        }
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_GETMINMAXINFO: {
        MINMAXINFO* mmi = (MINMAXINFO*)lp;
        int fw = 0, fh = 0;
        FrameSize(g_dpi, &fw, &fh);
        mmi->ptMinTrackSize.x = mmi->ptMaxTrackSize.x = S(kBaseW) + fw;
        mmi->ptMinTrackSize.y = mmi->ptMaxTrackSize.y = S(kBaseH) + fh;
        return 0;
    }

    case WM_DPICHANGED: {
        RECT* suggested = (RECT*)lp;
        HMONITOR mon = suggested
                           ? MonitorFromRect(suggested, MONITOR_DEFAULTTONEAREST)
                           : MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        ApplyLayout((UINT)LOWORD(wp), mon);
        return 0;
    }

    case WM_DESTROY:
        DestroyFonts();
        if (g_whiteBrush) {
            DeleteObject(g_whiteBrush);
            g_whiteBrush = nullptr;
        }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static bool HasCliArg(int argc, wchar_t** argv)
{
    for (int i = 1; i < argc; ++i) {
        if (argv[i][0] == L'-')
            return true;
    }
    return false;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int)
{
    SetThreadUILanguage(MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED));

    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argv && HasCliArg(argc, argv)) {
        int rc = CliMain(argc, argv);
        LocalFree(argv);
        return rc;
    }
    if (argv)
        LocalFree(argv);

    typedef BOOL(WINAPI * SetDpiCtxFn)(HANDLE);
    SetDpiCtxFn setDpi = (SetDpiCtxFn)GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                                     "SetProcessDpiAwarenessContext");
    if (setDpi)
        setDpi((HANDLE)-4); // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2

    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gsi;
    ULONG_PTR gdipToken = 0;
    if (Gdiplus::GdiplusStartup(&gdipToken, &gsi, nullptr) != Gdiplus::Ok)
        return 1;
    LoadCover(inst);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hIcon = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON, 0, 0,
                                 LR_DEFAULTSIZE | LR_DEFAULTCOLOR);
    if (!wc.hIcon)
        wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hIconSm = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON,
                                   GetSystemMetrics(SM_CXSMICON),
                                   GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
    wc.lpszClassName = L"FairStrikeWidePatchWnd";
    RegisterClassExW(&wc);

    RECT rc = {0, 0, kBaseW, kBaseH};
    AdjustWindowForDpi(&rc, 96);
    HWND hwnd = CreateWindowExW(kExStyle, wc.lpszClassName, kAppTitle, kStyle, CW_USEDEFAULT,
                                CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, nullptr,
                                nullptr, inst, nullptr);
    if (!hwnd) {
        FreeCover();
        Gdiplus::GdiplusShutdown(gdipToken);
        CoUninitialize();
        return 1;
    }
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    FreeCover();
    Gdiplus::GdiplusShutdown(gdipToken);
    CoUninitialize();
    return (int)msg.wParam;
}

#else

int wmain(int argc, wchar_t** argv)
{
    return CliMain(argc, argv);
}

#endif
