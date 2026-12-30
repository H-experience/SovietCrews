// Read-only compatibility check for Roadworks Traffic 0.2.3 and 0.3.1.
// Neither plugin exports its status. Check the actual routing rules, never
// call another mod's code, and fall back to the usual rules on any mismatch.
#pragma once
#include "game.h"

namespace Roadworks {
inline bool installed() {
    HMODULE mod = GetModuleHandleW(L"RoadworksTraffic.dll");
    if (!mod) return false;

    // Both speed overrides must point into the same loaded plugin.
    for (uintptr_t site : {0x1403dc450_g, 0x1403dc650_g}) {
        if (memcmp((void *)site, "\xff\x25\0\0\0\0", 6)) return false;
        void *target;
        memcpy(&target, (void *)(site + 6), sizeof target);
        MEMORY_BASIC_INFORMATION region{};
        if (!VirtualQuery(target, &region, sizeof region) || region.AllocationBase != mod) return false;
    }

    // FNV-1a fingerprints of the 137 bytes produced by RoadPredicate in
    // both releases. Rows: pedestrians off/on. Columns: RBX/RDI variants.
    // These are independent of where the loader allocates the routines.
    constexpr uint64_t expected[2][2] = {
        {0x95c719a0d6a36420ULL, 0x84cfd3ec1a8e608cULL},
        {0x448b2cbb8cac181cULL, 0x4376b19f2eefd810ULL}
    };
    const uintptr_t sites[] = {0x14059f9fb_g, 0x14059fa10_g, 0x1405a0541_g, 0x1405a0f91_g};
    bool pedestrians = false;
    for (int i = 0; i < 4; ++i) {
        const auto *call = (const unsigned char *)sites[i];
        if (call[0] != 0xe8 || call[5] != 0x90 || call[6] != 0x90) return false;
        int32_t displacement;
        memcpy(&displacement, call + 1, sizeof displacement);
        unsigned char code[137];
        if (!ReadProcessMemory(GetCurrentProcess(), (void *)(sites[i] + 5 + displacement), code, sizeof code, nullptr)) return false;
        uint64_t hash = 14695981039346656037ULL;
        for (auto byte : code) hash = (hash ^ byte) * 1099511628211ULL;
        if (i == 0) pedestrians = hash == expected[1][0];
        if (hash != expected[pedestrians][i == 3]) return false;
    }
    return true;
}

// The extra search follows finished roads and committed ground roadworks.
// Paused work still carries traffic. Never cross an unfinished bridge or tunnel.
inline bool passable(P line) {
    if (at<int>(line, 0x12c) != 0) return false;
    if (at<char>(line, 0x141)) return true;
    if (at<char>(line, 0x140)) return false;
    int level = at<int>(line, 0x120);
    P job = at<P>(line, 0x138);
    return level >= -1 && level <= 8 && job && !at<char>(job, bld::demolished);
}
}
