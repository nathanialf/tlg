/* src/include/tlg_game_object002c0420.h: the scene node the type at
 * 0x57cb848 names, as far as its two readers go (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT002C0420_H
#define TLG_GAME_OBJECT002C0420_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the locked array of pointers at +0x240 of a node whose
 * class is not traced further (its spin lock at +0x254): the child
 * FUN_00c57870 finds in an object's node for the type at 0x57cb848
 * (FUN_002d9720). FUN_002c0420 and FUN_002c0550, the array's count and an
 * element, are called together from 0x2c5b8b to 0x2c6032. The elements are
 * not traced here. */
struct Element002c0550; /* derived name */

struct Object002c0420 : Object016b85e0 { /* derived name */
    u8 unknown238[0x8];
    Array01343a80<Element002c0550 *> elements; /* +0x240 */
};

int FUN_002c0420(Object002c0420 *self);                         /* derived name */
Element002c0550 *FUN_002c0550(Object002c0420 *self, int index); /* derived name */

#endif
