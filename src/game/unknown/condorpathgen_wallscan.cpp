/* src/game/unknown/condorpathgen_wallscan.cpp: the wall scan's answer of the
 * registered "CondorPathGen" (tlg_game_object016a8430.h; docs/TARGETS.md). */
#include "tlg_game_object016a8430.h"

/* derived names: the samples walked a step at a time to the first two in a
 * row that fall short of the distance, each kept at +0x3500 while bit 13 of
 * the flags is set (the kept sample's first float made -1 before the walk).
 * A function of another file than its caller's, FUN_003cc680, which holds it
 * in line by the link: its answer is still an integer at 0x3cc89e
 * (`vcvtsi2ss`), where one written in the caller's unit is folded to the
 * float pushed (docs/COOKBOOK.md 11750's nested phi), and the distance is
 * read once, before the loop (0x3cc815), though it is taken by reference. */
int Holder00301740::wallScanResult(const float &distance, float *length)
{
    if (flags & 0x2000)
        kept.reach.unknown0 = -1.0f;
    float walked = 0.0f;
    int run = 0;
    for (unsigned i = 0; i < samples.size(); ++i) {
        if (distance > samples.at(i).reach.distance) {
            if (flags & 0x2000)
                kept = samples.at(i);
            if (run > 0) {
                *length = walked;
                return 1;
            }
            ++run;
        } else {
            run = 0;
        }
        walked += step;
    }
    *length = walked;
    return 0;
}
