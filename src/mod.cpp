// SovietCrews.dll: construction machines go on to the next site for Workers & Resources: Soviet Republic.
#include <algorithm>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#define VERSION "0.1.3"
static FILE *logFile;
#define clock_ clockNow()
static double clockNow();
static void say(const char *fmt, ...) {
    if (!logFile) return;
    fprintf(logFile, "[%9.2f] ", clock_);
    va_list a; va_start(a, fmt); vfprintf(logFile, fmt, a); va_end(a);
    fputc('\n', logFile); fflush(logFile);
}
#define trace say
#include "crews.h"

// Full path of a file next to this DLL: the game's folder, or the Workshop folder when TesmioLoader found us there.
static const char *beside(const char *file) {
    static char p[MAX_PATH + 100];
    HMODULE me = nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (const char *)&beside, &me);
    DWORD n = GetModuleFileNameA(me, p, MAX_PATH);
    while (n && p[n - 1] != '\\' && p[n - 1] != '/') n--;
    lstrcpynA(p + n, file, (int)(sizeof p - n));
    return p;
}
static void (*recallOrig)(P, P, char, char, char, char);
static void (*deleteOrig)(P, P, char);
static void (*toolsOrig)(P);
static double clockNow() { return crews.now; }
#ifdef SC_LAB
#include "lab.inc"
#endif

static char onDriveHome(P g, P v) {
#ifdef SC_LAB
    if (watched(v) && !crews.held.count(v)) say("%s drive home, from %p", vname(v), __builtin_return_address(0));
#endif
    uintptr_t from = (uintptr_t)__builtin_return_address(0);
    if (from > 0x1401719a0_g && from < 0x140175b0d_g && crews.leaves(v, false)) return 1; // the site has no work for it
    if (from > 0x14017acb0_g && from < 0x14017b372_g) crews.leaves(v, true);               // the site is finished or was taken off the list
    return driveHomeOrig(g, v);
}
static void onRecall(P g, P v, char a, char b, char c, char d) {
#ifdef SC_LAB
    if (watched(v)) say("%s RECALL (jumps home), from %p", vname(v), __builtin_return_address(0));
#endif
    recallOrig(g, v, a, b, c, d);
}
static char onAssign(P g, Task *t, P office) {
    if (crews.enabled && t->site && office && Crews::roadOffice(office) && !crews.reachable(t->site)) { // the game would send the vehicle home by a jump and strike the site off the list
        crews.kept++;
        static std::set<P> told; // once per site is enough
        if (told.size() < 500 && told.insert(t->site).second) say("a piece of road cannot be reached yet, it stays on the list");
#ifdef SC_LAB
        if (!labVerify) return 0;
        char v = assignOrig(g, t, office); if (v) say("WRONG: %s can be reached", sname(t->site)); return v;
#else
        return 0;
#endif
    }
    char r = assignOrig(g, t, office);
#ifdef SC_LAB
    if (t->vehicle && watched(t->vehicle)) say("%s gets %s%s, flatbed %p, result %d, from %p", vname(t->vehicle), sname(t->site), "", t->flatbed, r, __builtin_return_address(0));
#endif
    return r;
}
static void onDelete(P g, P b, char c) {
#ifdef SC_LAB
    if (b && at<P>(b, bld::line)) say("site %s goes, progress %.3f, %d vehicles in it", sname(b), at<float>(b, bld::progress), at<Vec>(b, bld::vehicles).size());
#endif
    deleteOrig(g, b, c);
}
static void onTools(P g) {
    crews.tick(gameSeconds());
#ifdef SC_LAB
    lab();
#endif
    toolsOrig(g);
}

static void onLoad(void *) { say("map loads"); crews.clear(); }

static Hook hooks[] = {
    {"tools", 0x14032b8c0_g, "40 55 41 54 41 55 41 56 41 57 48 8d ac 24 e0 db ff ff", (void *)onTools, false, (void **)&toolsOrig},
    {"load", 0x140455300_g, "40 55 41 54 41 55 41 56 41 57 48 8d ac 24 f0 33 ff ff", (void *)onLoad, true, nullptr},
    {"new game", 0x140453720_g, "48 8b c4 55 41 56 41 57 48 8d a8 98 fa ff ff", (void *)onLoad, true, nullptr},
    {"drive home", 0x14041ec10_g, "40 53 48 83 ec 20 4c 8b 9a f0 04 00 00 48 8b da", (void *)onDriveHome, false, (void **)&driveHomeOrig},
    {"recall", 0x14041f0f0_g, "48 8b c4 44 88 48 20 48 89 50 10 48 89 48 08", (void *)onRecall, false, (void **)&recallOrig},
    {"assign", 0x140169440_g, "48 8b c4 41 56 48 81 ec 80 00 00 00 48 c7 40 a8 fe ff ff ff", (void *)onAssign, false, (void **)&assignOrig},
    {"delete building", 0x14017b600_g, "48 8b c4 44 88 40 18 48 89 48 08 55 53 56 57", (void *)onDelete, false, (void **)&deleteOrig},
};

static int off(const char *why) {
    say("mod is OFF: %s", why);
    char m[400]; snprintf(m, sizeof m, "Your Shift Ends When the Road Ends is switched off for this run:\n%s\n\nThe game starts without it. Your saves are not affected.", why);
    MessageBoxA(nullptr, m, "Your Shift Ends When the Road Ends " VERSION, MB_ICONWARNING | MB_SETFOREGROUND);
    return 1;
}
static int hookGame() {
    if (!engine.load()) return off("a function of the game engine was not found.");
    for (auto &h : hooks) if (!hookCheck(h)) { say("unexpected code at %s", h.name); return off("another mod changed the same game code in a way this mod does not know."); }
    unsigned char *page = (unsigned char *)VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!page) return off("no memory for the hooks.");
    for (auto &h : hooks) say("hook %s: %s%s", h.name, hookInstall(h, page) ? "ok" : "FAILED", h.chained ? " (after another mod)" : "");
    const char *ini = beside("SovietCrews.ini");
    crews.wait = GetPrivateProfileIntA("SovietCrews", "Wait", 1, ini);
    crews.waitDays = (float)GetPrivateProfileIntA("SovietCrews", "WaitDays", 20, ini);
    say("ready, wait %d, at most %.0f days", crews.wait, crews.waitDays);
    return 0;
}
static int start(bool wait) {
    static bool started;
    if (started) return 0;
    started = true;
    // A second copy (one in the game's folder, one from the Workshop) must not hook the game again.
    char once[60]; snprintf(once, sizeof once, "SovietCrews-%lu", GetCurrentProcessId());
    CreateMutexA(nullptr, FALSE, once);
    if (GetLastError() == ERROR_ALREADY_EXISTS) return 1;
    logFile = fopen("SovietCrews.log", "w");
    say("Your Shift Ends When the Road Ends " VERSION ", game at %llx", (unsigned long long)GetModuleHandleW(nullptr));
    HMODULE exe = GetModuleHandleW(nullptr);
    auto *nt = (IMAGE_NT_HEADERS64 *)((char *)exe + ((IMAGE_DOS_HEADER *)exe)->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != GAME_BUILD) return off("this game version is not supported yet. Look for a newer version of the mod.");
    if (wait && atGameStart(0x1409ddbf8_g, 0x14089172c_g, [] { hookGame(); })) { say("waiting for the other plugins"); return 0; }
    return hookGame();
}
extern "C" __declspec(dllexport) int Mod_Start(void) { return start(false); }
// Both launchers finish every plugin's Init before calling Start. Move Node needs
// the original tool dispatcher during Init, even if we are first in the list.
extern "C" __declspec(dllexport) unsigned TsmPluginApiVersion(void) { return 3; } // the oldest it takes; we use nothing from it
extern "C" __declspec(dllexport) int TsmPluginInit(const void *, const char **info) { // info: name, version
    info[0] = "SovietCrews"; info[1] = VERSION;
    return 0;
}
extern "C" __declspec(dllexport) int TsmPluginStart(void) {
    return start(true);
}
BOOL WINAPI DllMain(HINSTANCE, DWORD, LPVOID) { return TRUE; }
