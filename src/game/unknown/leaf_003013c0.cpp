/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: FUN_003013c0, called by FUN_002fed80 and slot 15
 * (FUN_00301740): every part the object holds stopped (FUN_00516350 on each
 * that is set, in this order; +0x560 twice), those of the array at +0x628
 * (its count read once), those of the array at +0x670 handed to
 * FUN_00c57220 first (each read again after it), then the array at +0x670
 * emptied (its references released, its block kept) */
void FUN_003013c0(Object016a8430 *self)
{
    if (self->part120)
        FUN_00516350(self->part120);
    if (self->part560)
        FUN_00516350(self->part560);
    if (self->part5c8)
        FUN_00516350(self->part5c8);
    if (self->part5d8)
        FUN_00516350(self->part5d8);
    if (self->part618)
        FUN_00516350(self->part618);
    if (self->part610)
        FUN_00516350(self->part610);
    if (self->part608)
        FUN_00516350(self->part608);
    if (self->part568)
        FUN_00516350(self->part568);
    if (self->part5f0)
        FUN_00516350(self->part5f0);
    if (self->part5f8)
        FUN_00516350(self->part5f8);
    if (self->part5e0)
        FUN_00516350(self->part5e0);
    if (self->part5e8)
        FUN_00516350(self->part5e8);
    if (self->part570)
        FUN_00516350(self->part570);
    if (self->part560)
        FUN_00516350(self->part560);
    if (self->part5c0)
        FUN_00516350(self->part5c0);
    if (self->part5d0)
        FUN_00516350(self->part5d0);
    if (self->part600)
        FUN_00516350(self->part600);
    if (self->part648)
        FUN_00516350(self->part648);
    if (self->part650)
        FUN_00516350(self->part650);
    if (self->part588)
        FUN_00516350(self->part588);
    if (self->part590)
        FUN_00516350(self->part590);
    if (self->part598)
        FUN_00516350(self->part598);
    if (self->part5a0)
        FUN_00516350(self->part5a0);
    if (self->part5a8)
        FUN_00516350(self->part5a8);
    if (self->part5b0)
        FUN_00516350(self->part5b0);
    if (self->part5b8)
        FUN_00516350(self->part5b8);
    if (self->part658)
        FUN_00516350(self->part658);
    if (self->part660)
        FUN_00516350(self->part660);
    if (self->part668)
        FUN_00516350(self->part668);
    const unsigned parts = self->parts628.size();
    for (unsigned i = 0; i < parts; ++i)
        if (Object016ab1d8 *part = self->parts628.at(i).get())
            FUN_00516350(part);
    const unsigned held = self->parts670.size();
    for (unsigned i = 0; i < held; ++i) {
        if (self->parts670.at(i).get()) {
            FUN_00c57220(self->parts670.at(i).get());
            if (Object016ab1d8 *part = self->parts670.at(i).get())
                FUN_00516350(part);
        }
    }
    self->parts670.removeAll();
}
