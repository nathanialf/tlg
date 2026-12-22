/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_libc.h"
#include "tlg_game_object0136a700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived name: FUN_0136a700's reset (leaf_0136a700.cpp) with the second
 * record's two free points and its int set besides, and the two arrays
 * emptied with their blocks kept (no capacity test after the counts'
 * clearing, 0x13651cf and 0x1365235) */
void Object0136a700::restart()
{
    record0.reset();
    recordC0.reset();
    recordC0.point40.set(D_5814c80);
    recordC0.point50.set(D_5814c80);
    recordC0.unknown1e8 = 0;
    memset(cleared2e0, 0, sizeof(cleared2e0));
    unknown338 = -1;
    unknown33c = -1;
    unknown340 = 0;
    unknown344 = 0;
    unknown348 = 0;
    held350.clear();
    point370.set(D_5814c80);
    point380.set(D_5814c80);
    point390.set(D_5814c80);
    record3a0.reset();
    record3a0.unknown6c = 0;
    record410.reset();
    record480.reset();
    record480.unknown6c = 0;
    unknown4f0 = 0;
    unknown4f4 = 0;
    unknown4f8 = 0;
    unknown500 = 0;
    point510.set(D_5814c80);
    unknown520 = 0;
    unknown530 = 0.0f;
    distance534 = FLT_MAX;
    held538.removeAll();
    names550.removeAll();
}
