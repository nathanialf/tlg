/* src/include/tlg_game_object00ced6d0.h: the object FUN_00ced6d0 sets a
 * reference of (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00CED6D0_H
#define TLG_GAME_OBJECT00CED6D0_H

#include "tlg_game_node.h"

/* derived names: an object over the root class (FUN_00e8db10 makes it with
 * the type at 0x5945fa0 and marks it in bit 0 of the root's +0x16), holding
 * a counted reference at +0x68 that FUN_00ced6d0 sets by compare-and-swap.
 * The ints at +0x5c and +0x60 and the bit 0 of +0xac are set by
 * FUN_00e8db10, each change marked in bit 2 of the root's flags at +0x20.
 * The rest is not traced. */
class Object00ced6d0 : public Object016b9108 /* derived name */
{
  public:
    /* a change marked in the flags only when the value differs (0xe8dc4f) */
    void set5c(int value) /* derived name */
    {
        if (unknown5c != value) {
            unknown5c = value;
            flags |= 4;
        }
    }

    void set60(int value) /* derived name */
    {
        if (unknown60 != value) {
            unknown60 = value;
            flags |= 4;
        }
    }

    u8 unknown24[0x38];
    int unknown5c; /* +0x5c */
    int unknown60; /* +0x60 */
    u8 unknown64[0x4];
    AtomicRef0045c470<Object016b9108> unknown68; /* +0x68 */
    u8 unknown70[0x3c];
    int unknownac; /* +0xac */
};

/* the object set: a class of its own over the counted one (the pointer is
 * converted before the exchange: AtomicRef0045c470's set) */
class Value00ced6d0 : public Object016b9108 /* derived name */
{
};

void FUN_00ced6d0(Object00ced6d0 *self, Value00ced6d0 *value); /* derived name */

#endif
