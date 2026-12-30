// The rules: what a machine does when its work at a site ends. It only ever drives, with the game's own route search.
#pragma once
#include "game.h"
#include "roadworks.h"
#include <map>
#include <set>
#include <vector>
static char (*driveHomeOrig)(P, P);
static char (*assignOrig)(P, Task *, P);

struct Crews {
    bool enabled = true, wait = true;
    double now = 0;                       // game seconds since the map was loaded, a day is 60
    float waitDays = 20, stallDays = 5;   // longest wait, and longest wait without any progress
    float nearHome = 150;                 // closer to the office than this, waiting makes no sense
    struct Hold { P site; double since, moved; float progress; };
    struct Freed { P hub[2]; double at; };
    std::map<P, Hold> held;               // machines that wait at a site
    std::map<P, Freed> freed;             // machines whose piece of road was just finished
    std::set<P> letGo;                    // waited long enough, may go home
    std::map<std::pair<P, P>, double> noWay; // machine, site: do not try again before
    std::vector<P> offices; double officesAt = -99, tickAt = 0;
    int sentOn = 0, waited = 0, kept = 0;

    void clear() { checkedTraffic = traffic = false; held.clear(); freed.clear(); letGo.clear(); noWay.clear(); offices.clear(); officesAt = -99; tickAt = now = 0; }

    static bool roadOffice(P o) { return kindOf(o) == CONSTRUCTION_OFFICE && subKindOf(o) != HELICOPTER; }
    static bool machine(P v) {
        P t = typeOf(v);
        return t && at<int>(t, vt::transport) == MACHINE && at<int>(t, vt::kind) == 1 && !at<P>(v, veh::train) && at<float>(t, vt::topSpeed) >= 1 && roadOffice(at<P>(v, veh::home));
    }
    static bool open(P s) { return at<char>(s, bld::active) && !at<char>(s, bld::paidRub) && !at<char>(s, bld::paidUsd) && !at<char>(s, bld::demolished) && at<float>(s, bld::progress) < 1; }
    static bool isRoad(P s) { P l = at<P>(s, bld::line); return l && at<int>(l, 300) == 0; }
    static P hub(P s, int i) { return at<P>(at<P>(s, bld::line), 0x20 + 8 * i); }
    // Check once per map, after the loaders have started every plugin.
    bool checkedTraffic = false, traffic = false;
    bool reachable(P s) {
        if (!isRoad(s)) return true;
        if (!checkedTraffic) {
            traffic = Roadworks::installed();
            checkedTraffic = true;
            if (traffic) say("Roadworks Traffic active: crews can cross eligible ground roadworks");
        }
        // Keep the original search intact. Only reconsider a rejected site.
        return connected(s, false) || (traffic && connected(s, true));
    }
    static bool passable(P f) { P w = at<P>(f, 0x138); return !w || at<char>(w, bld::demolished) || isReconstruction(game, w); }
    static bool connected(P s, bool throughWorks) {
        P line = at<P>(s, bld::line); std::vector<P> open; std::set<P> seen;
        for (int i = 0; i < 2; i++) { P h = hub(s, i); if (!h) return !throughWorks; if (seen.insert(h).second) open.push_back(h); }
        while (!open.empty()) {
            P h = open.back(); open.pop_back();
            if (at<Vec>(h, 0x70).size()) return true;
            // A large cluster of unfinished jobs alone proves no connection.
            if (seen.size() > 300) return !throughWorks;
            Vec &f = at<Vec>(h, 0x28);
            for (int k = 0; k < f.size(); k++) {
                if (!f[k] || f[k] == line || !(throughWorks ? Roadworks::passable(f[k]) : passable(f[k]))) continue;
                for (int i = 0; i < 2; i++) { P n = at<P>(f[k], 0x20 + 8 * i); if (n && seen.insert(n).second) open.push_back(n); }
            }
        }
        return false;
    }
    static bool fit(P v, float fuel = .25f) { // enough fuel to go on, no order to go somewhere else
        if (at<P>(v, veh::newHome) || at<P>(v, veh::refuel) || at<char>(v, veh::repair) || at<P>(v, veh::on)) return false;
        P o = at<P>(v, veh::home); if (at<char>(o, bld::onlyTrucks) && at<float>(typeOf(v), vt::topSpeed) < 40) return false; // the player wants flatbeds
        float tank = at<float>(typeOf(v), 0x86d4);
        return at<int>(game, 0x5d8) != 2 || tank <= 0 || at<float>(v, 0x5f0) > tank * fuel;
    }
    static bool goingHome(P v) { P h = at<P>(v, veh::home); Vec &s = at<Vec>(v, veh::stops); int k = at<int>(v, veh::stop); return !at<P>(v, veh::inside) && k >= 0 && k < s.size() && s[k] == h; }
    static int phases(P s) { return (int)((at<P>(s, bld::phases + 8) - at<P>(s, bld::phases)) / PHASE); }
    // Will a phase from number "from" on need this machine, with a place for it?
    static bool usefulLater(P v, P s, int from, P waitingAt) {
        for (int i = from < 0 ? 0 : from, n = phases(s); i < n; i++) {
            if (!isUseful(game, v, s, i)) continue;
            int places = at<int>(at<P>(s, bld::phases) + i * PHASE, PLACES), taken = 0;
            Vec &o = at<Vec>(waitingAt, bld::vehicles);
            for (int k = 0; k < o.size(); k++) if (o[k] != v && typeOf(o[k]) && at<int>(typeOf(o[k]), vt::transport) == MACHINE && isUseful(game, o[k], s, i)) taken++;
            if (taken < places) return true;
        }
        return false;
    }
    // Does this office build that piece, or will it once the piece can be reached?
    static bool ours(P office, P s) { return at<Vec>(office, bld::sites).has(s) || (at<int>(office, 0xfc8) > 0 && !at<char>(office, 0x11c1)); }

    // The best site of the office for this machine right now, by the game's own test (goods, people, places, work left).
    P pick(P v) {
        P office = at<P>(v, veh::home), best = nullptr; int bestPriority = 0; float bestWay = 0; V3 here = whereIs(v), home = placeOf(office);
        Vec sites = at<Vec>(office, bld::sites);
        for (int i = 0; i < sites.size(); i++) {
            P s = sites[i]; if (s == at<P>(v, veh::inside) || !at<char>(s, bld::active) || !reachable(s)) continue;
            auto no = noWay.find({v, s}); if (no != noWay.end() && no->second > now) continue;
            Task t; taskForMachine(game, &t, s, v, 0, 0);
            if (!t.site || t.urgency <= 0) continue;
            V3 p = placeOf(s); float way = flat(here, p);
            if (way > flat(home, p) && spareAtHome(office, v, s)) continue; // one from the office is there sooner
            int pr = at<int>(s, bld::priority);
            if (!best || pr > bestPriority || (pr == bestPriority && way < bestWay)) best = s, bestPriority = pr, bestWay = way;
        }
        return best;
    }
    static bool spareAtHome(P office, P v, P s) {
        Vec &o = at<Vec>(office, bld::vehicles); int phase = currentPhase(game, s);
        for (int k = 0; k < o.size(); k++) if (o[k] != v && at<P>(o[k], veh::inside) == office && machine(o[k]) && isUseful(game, o[k], s, phase) && freeForDispatch(o[k], 0)) return true;
        return false;
    }
    // Same steps as the game's own order to a machine. No jump home if there is no way.
    bool go(P v, P s) {
        clearSchedule(v, 1, 0);
        if (!addStop(v, s, -1, 1)) { noWay[{v, s}] = now + 60; return false; }
        P last = at<P>(v, 0x640) - 0x198; last[0] = 0; last[0xc8] = 1; at<float>(last, 0xcc) = 1;
        at<char>(v, 0x5fd) = 0;
        if (!findRoute(v, 0, 0, 0)) { noWay[{v, s}] = now + 60; return false; }
        at<int>(v, veh::state) = 8; at<float>(v, veh::timer) = 0; at<char>(v, veh::lost) = 0;
        held.erase(v); freed.erase(v); letGo.erase(v); sentOn++;
        return true;
    }
    bool wantsToWait(P v, P s) {
        if (!wait || !isRoad(s) || !open(s) || letGo.count(v)) return false;
        P office = at<P>(v, veh::home);
        if (flat(placeOf(office), placeOf(s)) < nearHome || !at<Vec>(office, bld::sites).has(s)) return false;
        if (usefulLater(v, s, currentPhase(game, s) + 1, s)) return true;
        for (int i = 0; i < 2; i++) { // the next piece, which opens when this one is finished
            Vec &f = at<Vec>(hub(s, i), 0x28);
            for (int k = 0; k < f.size(); k++) { P n = at<P>(f[k], 0x138); if (n && n != s && open(n) && isRoad(n) && !reachable(n) && ours(office, n) && usefulLater(v, n, currentPhase(game, n), s)) return true; }
        }
        return false;
    }
    // The game sends a machine home from a site. True: it has something better to do.
    bool leaves(P v, bool finished) {
        P s = at<P>(v, veh::inside);
        if (!enabled || !s || !machine(v) || s == at<P>(v, veh::home)) return false;
        if (finished) { if (isRoad(s)) freed[v] = {{hub(s, 0), hub(s, 1)}, now}; held.erase(v); letGo.erase(v); return false; }
        if (!fit(v)) { trace("v%d has to go home, fuel %.4f of %.4f", at<int>(v, 4), at<float>(v, 0x5f0), at<float>(typeOf(v), 0x86d4)); held.erase(v); return false; }
        auto h = held.find(v);
        if (h != held.end() && h->second.site == s) return true; // tick() looks after it
        if (P next = pick(v)) if (go(v, next)) { trace("v%d sent on from a site", at<int>(v, 4)); return true; }
        if (!wantsToWait(v, s)) return false;
        held[v] = {s, now, now, at<float>(s, bld::progress)}; at<int>(v, veh::state) = -1; waited++;
        trace("v%d waits", at<int>(v, 4));
        return true;
    }
    void tick(float dt) {
        now += dt;
        if (!enabled || dt <= 0 || now - tickAt < 1) return;
        tickAt = now;
        if (now - officesAt > 3) { officesAt = now; offices.clear(); Vec &b = buildings(); for (int i = 0; i < b.size(); i++) if (roadOffice(b[i])) offices.push_back(b[i]); for (auto i = noWay.begin(); i != noWay.end();) i = i->second < now ? noWay.erase(i) : std::next(i); }
        std::set<P> seen;
        for (P o : offices) {
            if (!buildings().has(o)) { officesAt = -99; continue; }
            Vec list = at<Vec>(o, bld::vehicles); std::vector<P> all(list.b, list.e);
            for (P v : all) { if (at<P>(v, veh::home) != o || !machine(v)) continue; seen.insert(v); look(v, o); }
        }
        for (auto i = held.begin(); i != held.end();) i = seen.count(i->first) ? std::next(i) : held.erase(i);
        for (auto i = freed.begin(); i != freed.end();) i = seen.count(i->first) ? std::next(i) : freed.erase(i);
        for (auto i = letGo.begin(); i != letGo.end();) i = seen.count(*i) ? std::next(i) : letGo.erase(i);
    }
    void look(P v, P office) {
        P in = at<P>(v, veh::inside); auto h = held.find(v);
        if (in == office) { freed.erase(v); letGo.erase(v); }
        if (h != held.end()) {
            P s = h->second.site;
            if (in != s) { held.erase(h); return; }
            if (isUseful(game, v, s, currentPhase(game, s))) { at<int>(v, veh::state) = 8; held.erase(h); return; }
            if (at<float>(s, bld::progress) != h->second.progress) h->second.progress = at<float>(s, bld::progress), h->second.moved = now;
            P next = fit(v) ? pick(v) : nullptr;
            if (next && go(v, next)) { trace("v%d stops waiting, has work", at<int>(v, 4)); return; }
            if (!fit(v) || now - h->second.since > waitDays * 60 || now - h->second.moved > stallDays * 60 || !wantsToWait(v, s)) { trace("v%d stops waiting", at<int>(v, 4)); held.erase(v); letGo.insert(v); }
            return;
        }
        if (!goingHome(v) || !freeForDispatch(v, 1) || !fit(v, .35f)) return; // more than it needs to stay, so that it does not turn back on arrival
        auto fr = freed.find(v);
        if (P next = pick(v)) { Freed keep = fr != freed.end() ? fr->second : Freed{}; if (go(v, next)) { trace("v%d turns round", at<int>(v, 4)); return; } if (fr != freed.end()) freed[v] = keep; driveHomeOrig(game, v); return; }
        if (fr == freed.end() || !wait) return;
        if (now - fr->second.at > 30) { freed.erase(fr); return; }
        // Nothing to do yet, but the next piece of the road will need it soon: go there and wait.
        Vec sites = at<Vec>(office, bld::sites); P hubs[2] = {fr->second.hub[0], fr->second.hub[1]};
        for (int i = 0; i < sites.size(); i++) {
            P s = sites[i];
            if (!isRoad(s) || !open(s) || !reachable(s) || flat(placeOf(office), placeOf(s)) < nearHome) continue;
            bool joins = false; for (P a : hubs) joins |= a && (a == hub(s, 0) || a == hub(s, 1));
            auto no = noWay.find({v, s});
            if (!joins || (no != noWay.end() && no->second > now) || !usefulLater(v, s, currentPhase(game, s), s)) continue;
            if (go(v, s)) trace("v%d goes ahead to the next piece", at<int>(v, 4)); else driveHomeOrig(game, v);
            return;
        }
    }
};
static Crews crews;
