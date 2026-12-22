/* src/include/tlg_game_member057c9390_8d8.h: the record at +0x8d8 of the
 * object at +0x38 of the object the pointer at 0x57c9390 holds (game region;
 * docs/TARGETS.md) */
#ifndef TLG_GAME_MEMBER057C9390_8D8_H
#define TLG_GAME_MEMBER057C9390_8D8_H

#include "tlg_game_node.h"

struct Member057c9390_38_8d8 { /* derived name */
    u8 unknown0[0x28];
    Ref00503fb0<Object016b9108> unknown28; /* +0x28 */

    /* the object, null when none is held (member057c9390_8d8_node.cpp) */
    Object016b9108 *node() const; /* derived name */
};

#endif
