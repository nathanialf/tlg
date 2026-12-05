/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0136a700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived name: the record emptied, its points the w axis and its index -1 */
void Record01364c20::reset()
{
    point0.set(D_5814c80);
    point10.set(D_5814c80);
    point20.set(D_5814c80);
    unknown30 = 0;
    point40.set(D_5814c80);
    held50.clear();
    held58.clear();
    index60 = -1;
    name64.release();
    name68.release();
}
