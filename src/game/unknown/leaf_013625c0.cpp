/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"
#include "tlg_game_record013625c0.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived name: the record emptied, its points the w axis, its distances
 * the largest float and its indices -1 */
void Record013625c0::reset()
{
    index0 = -1;
    index4 = -1;
    distance8 = FLT_MAX;
    rangec = Range013625c0(FLT_MAX, FLT_MAX);
    point20.set(D_5814c80);
    point30.set(D_5814c80);
    for (int i = 0; i < 4; ++i)
        unknown40[i] = 0.0f;
    unknown50 = 0;
    distance54 = FLT_MAX;
    distance58 = FLT_MAX;
    unknown5c = 0.0f;
    unknown60 = 0;
    name64.release();
    distance68 = FLT_MAX;
    unknown6c = 0;
    unknown70 = 0;
    name74.release();
    name78.release();
    name7c.release();
    held80.clear();
    held88.clear();
    unknown90 = 0;
    unknown94 = 0;
    distance98 = FLT_MAX;
}
