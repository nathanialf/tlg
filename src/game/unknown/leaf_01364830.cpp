/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_libc.h"

#include "tlg_game_object0136a700.h"

/* derived names: the w and y axes of func_006dbd70.cpp's unit (its VECTOR_W
 * and VECTOR_Y, config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;
extern Value004af700 D_5814c90;

/* derived name: the record emptied, its points the w and y axes, its indices -1 */
void Record01364830::reset()
{
    unknown0 = 0;
    range8 = Range01364830(0.0f, FLT_MAX);
    point10.set(D_5814c80);
    point20.set(D_5814c90);
    point30.set(D_5814c90);
    memset(cleared60, 0, sizeof(cleared60));
    held70.clear();
    held78.clear();
    pair80 = Pair01364660(-1, -1);
    memset(cleared90, 0, sizeof(cleared90));
    unknownB0 = 0;
    indexB4 = -1;
    indexF0 = -1;
    unknownF4 = 0;
    unknownF8 = 0;
    unknown108 = 0;
    memset(cleared114, 0, sizeof(cleared114));
    unknown124 = 0;
    index128 = -1;
    point130.set(D_5814c80);
    point140.set(D_5814c90);
    held150.clear();
    memset(cleared160, 0, sizeof(cleared160));
    unknown180 = 0;
    index184 = -1;
    index1c0 = -1;
    unknown1c4 = 0;
    unknown1c8 = 0;
    memset(cleared1d0, 0, sizeof(cleared1d0));
    unknown1e0 = 0;
    best1e4 = -FLT_MAX;
    unknown1ec = 0.0f;
    unknown1f0 = 0;
    unknown104 = 1;
    memset(cleared1f8, 0, sizeof(cleared1f8));
    unknown20c[0] = 1;
    unknown20c[1] = 0;
    unknown20c[2] = 0;
    unknown20c[3] = 0;
}
