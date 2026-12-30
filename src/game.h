// Addresses and fields of the game that the mod uses (Steam build 26953348).
#pragma once
#include "hook.h"
#include <math.h>
#include <vector>
typedef unsigned char *P;
struct V3 { float x, y, z; };
struct Vec { P *b, *e, *c; int size() const { return (int)(e - b); } P operator[](int i) const { return b[i]; } bool has(P x) const { for (P *p = b; p < e; p++) if (*p == x) return true; return false; } };
template <class T> inline T &at(P o, int off) { return *(T *)(o + off); }

static const DWORD GAME_BUILD = 0x6B05A574;
static P const game = (P)0x140a1ef20_g;
static Vec &buildings() { return at<Vec>(game, 0x11bb8); }
static float gameSeconds() { return (*(float (**)(P, float, bool, bool))0x1408b1030_g)((P)0x140a1eef0_g, .001f, false, false); } // of this frame, 60 = a day, 0 when paused

namespace veh { enum { train = 0x398, cargo = 0x3b8, carried = 0x488, on = 0x4a0, inside = 0x4f0, home = 0x4f8, timer = 0x508, state = 0x50c, target = 0x528, refuel = 0x5e8, newHome = 0x600, stops = 0x680, stop = 0x698, speed = 0xd44, lost = 0xd59, reroute = 0xd78, type = 0x1748, repair = 0x1c08 }; }
namespace vt { enum { kind = 0x2b8, skills = 0x8630, transport = 0x8650, topSpeed = 0x8674 }; }
namespace bld { enum { type = 0x318, node = 0x320, line = 0x5d0, progress = 0x604, paidRub = 0x608, paidUsd = 0x609, phases = 0x610, active = 0x879, offices = 0x880, people = 0xbc0, vehicles = 0xc70, priority = 0xe04, onlyTrucks = 0xe11, demolished = 0xea8, sites = 0xf90 }; }
enum { MACHINE = 0x14, CONSTRUCTION_OFFICE = 0xc, RAIL_OFFICE = 0x1c };
static int kindOf(P b) { P t = b ? at<P>(b, bld::type) : nullptr; return t ? at<int>(t, 0x368) : -1; }
static int subKindOf(P b) { P t = b ? at<P>(b, bld::type) : nullptr; return t ? at<int>(t, 0x36c) : -1; }
static P typeOf(P v) { return at<P>(v, veh::type); }
static V3 hubPos(P h) { return at<V3>(h, 4); }

struct Task { P site, source, vehicle, flatbed, good; int skill; float urgency, share, rate; int priority; char more; };
static_assert(sizeof(Task) == 0x40, "layout of the game's task");
static const auto taskForMachine = (Task *(*)(P, Task *, P site, P vehicle, char onSite, char keep))0x140167c40_g;
static const auto currentPhase = (int (*)(P, P))0x1401668c0_g;
static const auto isUseful = (char (*)(P, P vehicle, P site, int phase))0x14016a5d0_g;
static const auto assignSite = (void (*)(P, P office, P site, float distance, char automatic, char))0x14017a5e0_g;
static const auto findRoute = (char (*)(P, char, char, char))0x1406ecf00_g;
static const auto clearSchedule = (void (*)(P, char, char))0x1406af020_g;
static const auto addStop = (char (*)(P, P, int, char))0x1406afac0_g;

static const auto freeForDispatch = (char (*)(P, char))0x1406f1700_g; // home or driving there, not worn out, no repair ordered
static const auto isReconstruction = (char (*)(P, P))0x1401c2a40_g;
enum { PHASE = 0x21b8, PLACES = 0x20b0, HELICOPTER = 0x21 };

struct Engine {
    V3 *(*position)(P, V3 *);
    bool load() { HMODULE d = GetModuleHandleA("C3DDLL64.dll"); return (position = (decltype(position))GetProcAddress(d, "?GetPosition@C3D_NODE@@QEAA?AVC3DVECTOR3@@XZ")) != nullptr; }
};
static Engine engine;
static V3 placeOf(P b) { // middle of a line, or the building
    V3 p{}; if (!b) return p;
    if (P l = at<P>(b, bld::line)) { V3 a = hubPos(at<P>(l, 0x20)), c = hubPos(at<P>(l, 0x28)); return {(a.x + c.x) / 2, (a.y + c.y) / 2, (a.z + c.z) / 2}; }
    engine.position(b + bld::node, &p); return p;
}
static V3 whereIs(P v) { V3 p; engine.position(v + 0xd98, &p); return p; }
static float flat(V3 a, V3 b) { return hypotf(a.x - b.x, a.z - b.z); }
