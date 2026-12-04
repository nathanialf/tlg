/* src/include/tlg_game_object00be8af0.h: the counted object whose lists
 * FUN_00be8af0 takes an object out of (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT00BE8AF0_H
#define TLG_GAME_OBJECT00BE8AF0_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the object FUN_0069cee0 takes an object out of (0x69ceff,
 * kind 3), held there by a counted reference: arrays of counted references
 * by kind at +0x3a40 */
struct Object00be8af0 : Counted00c14bc0 /* derived name */
{
    /* 0xbe8af0: the object's reference taken while the kind's array is
     * searched, dropped, then its element removed and the ones after it
     * moved down */
    void remove(Object016b9108 *object, unsigned kind); /* derived name */

    u8 unknownc[0x3a34];
    Array05943280<Ref00503fb0<Object016b9108>>
        lists[4]; /* +0x3a40, by kind (3 the largest seen; the count not traced) */
};

#endif
