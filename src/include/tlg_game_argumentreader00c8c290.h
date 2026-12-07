/* src/include/tlg_game_argumentreader00c8c290.h: the reader of one argument
 * of a script frame the game's argument readers take (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ARGUMENTREADER00C8C290_H
#define TLG_GAME_ARGUMENTREADER00C8C290_H

#include "tlg_types.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame for the readers
 * below (as leaf_002c40a0.cpp's), its index the argument's offset from the
 * first less the count of arguments */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    /* a reader made with its words at +0x14 and +0x18 (FUN_00a9a4b0: the
     * (2, 0) qword stored before the index is worked out, 0xa9a51f) */
    ArgumentReader00c8c290(lua_State *state_, int argument, int unknown14_, int unknown18_)
        : state(state_), unknown8(0), unknown14(unknown14_), unknown18(unknown18_)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

/* the names of an enumeration's values (tlg_game_command003e4440.h) */
class ValueNames00c8c570; /* derived name */

/* derived name: reads the reader's argument as an int: a number truncated,
 * a boolean 1 or 0, or with value names a string's value */
void FUN_00c8c570(ArgumentReader00c8c290 *reader, int *value, ValueNames00c8c570 *names);

#endif
