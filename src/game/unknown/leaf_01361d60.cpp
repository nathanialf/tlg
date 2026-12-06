/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_record01361d60.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

// NONMATCHING: 240/250, size equal: +0x64 and +0x70 are the base's single dwords now; the pair at +0x68 is stored as
// two dwords where the base makes one 8-byte constant (its first field sits at offset 0 of the pair, so its address is
// flat while the second's is nested: cookbook 27060; the base needs both nested on one base).
/* derived name: the record emptied, its points the w axis and its
 * distances the largest float */
void Record01361d60::reset()
{
    unknown0 = 0;
    held8.clear();
    held10.clear();
    held18.clear();
    point20.set(D_5814c80);
    pair30.set(FLT_MAX, 0.0f);
    point40.set(D_5814c80);
    for (int i = 0; i < 4; ++i)
        extent50[i] = FLT_MAX;
    distance60 = FLT_MAX;
    unknown64 = 0;
    pair68.set(0.0f, FLT_MAX);
    unknown70 = 0;
    point80.set(D_5814c80);
    point90.set(D_5814c80);
    pointa0.set(D_5814c80);
    pointb0.set(D_5814c80);
    pointc0.set(D_5814c80);
    distanced0 = FLT_MAX;
    for (int i = 0; i < 8; ++i)
        unknownd4[i] = 0.0f;
    unknown104 = 0;
    unknown10c = 0;
    name108.release();
    held110.clear();
    distance118 = FLT_MAX;
    indices11c = Indices01361d60(0, -1);
}
