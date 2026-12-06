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
    if (self->held120.get())
        FUN_00516350(self->held120.get());
    if (self->part560.get())
        FUN_00516350(self->part560.get());
    if (self->part5c8.get())
        FUN_00516350(self->part5c8.get());
    if (self->part5d8.get())
        FUN_00516350(self->part5d8.get());
    if (self->part618.get())
        FUN_00516350(self->part618.get());
    if (self->part610.get())
        FUN_00516350(self->part610.get());
    if (self->part608.get())
        FUN_00516350(self->part608.get());
    if (self->part568.get())
        FUN_00516350(self->part568.get());
    if (self->part5f0.get())
        FUN_00516350(self->part5f0.get());
    if (self->part5f8.get())
        FUN_00516350(self->part5f8.get());
    if (self->part5e0.get())
        FUN_00516350(self->part5e0.get());
    if (self->part5e8.get())
        FUN_00516350(self->part5e8.get());
    if (self->part570.get())
        FUN_00516350(self->part570.get());
    if (self->part560.get())
        FUN_00516350(self->part560.get());
    if (self->part5c0.get())
        FUN_00516350(self->part5c0.get());
    if (self->part5d0.get())
        FUN_00516350(self->part5d0.get());
    if (self->part600.get())
        FUN_00516350(self->part600.get());
    if (self->part648.get())
        FUN_00516350(self->part648.get());
    if (self->part650.get())
        FUN_00516350(self->part650.get());
    if (self->part588.get())
        FUN_00516350(self->part588.get());
    if (self->part590.get())
        FUN_00516350(self->part590.get());
    if (self->part598.get())
        FUN_00516350(self->part598.get());
    if (self->part5a0.get())
        FUN_00516350(self->part5a0.get());
    if (self->part5a8.get())
        FUN_00516350(self->part5a8.get());
    if (self->part5b0.get())
        FUN_00516350(self->part5b0.get());
    if (self->part5b8.get())
        FUN_00516350(self->part5b8.get());
    if (self->part658.get())
        FUN_00516350(self->part658.get());
    if (self->part660.get())
        FUN_00516350(self->part660.get());
    if (self->part668.get())
        FUN_00516350(self->part668.get());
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
