// Isolated graph fixture for the lab build. No pointers into the running map.
static void testRoadworks() {
    alignas(8) unsigned char site[0x600]{}, job[0xf00]{}, target[0x150]{}, approach[0x150]{};
    alignas(8) unsigned char a[0x90]{}, b[0x90]{}, c[0x90]{};
    at<P>(site, bld::line) = target;
    at<P>(target, 0x20) = a;
    at<P>(target, 0x28) = b;
    at<P>(approach, 0x20) = b;
    at<P>(approach, 0x28) = c;
    at<P>(approach, 0x138) = job;
    P edges[] = {target, approach};
    at<Vec>(b, 0x28) = {edges, edges + 2, edges + 2};
    at<Vec>(c, 0x28) = {edges + 1, edges + 2, edges + 2};
    auto check = [&](const char *name, bool expected) {
        say("traffic test %s: %s", name, Crews::connected(site, true) == expected ? "ok" : "FAIL");
    };
    check("disconnected", false);
    P buildings[] = {job};
    at<Vec>(c, 0x70) = {buildings, buildings + 1, buildings + 1};
    check("paused", true);
    at<char>(job, bld::active) = 1;
    check("active", true);
    at<char>(job, bld::demolished) = 1;
    check("demolition", false);
    at<char>(job, bld::demolished) = 0;
    at<char>(approach, 0x140) = 1;
    check("blueprint", false);
    at<char>(approach, 0x140) = 0;
    at<int>(approach, 0x12c) = 4;
    check("footpath", false);
    at<int>(approach, 0x12c) = 0;
    at<int>(approach, 0x120) = 10;
    check("unfinished bridge", false);
    at<int>(approach, 0x120) = 20;
    check("unfinished tunnel", false);
    at<int>(approach, 0x120) = 1;
    at<P>(approach, 0x138) = nullptr;
    check("no job", false);
    at<char>(approach, 0x141) = 1;
    check("finished", true);
}
