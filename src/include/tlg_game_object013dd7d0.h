/* src/include/tlg_game_object013dd7d0.h: the object whose destructor is
 * 0x13dd7d0 (game region; docs/TARGETS.md), two of them at +0x880 and +0x8a8
 * of Object016d7498 (tlg_game_object016c23e0.h). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT013DD7D0_H
#define TLG_GAME_OBJECT013DD7D0_H

#include "tlg_game_node.h"

/* derived names: an object that holds counted references at +0x0, +0x8,
 * +0x10, +0x18 and an int at +0x20. The destructor (leaf_013dd7d0.cpp) drops
 * the references, the last declared first; a function of its own in the
 * executable (no vtable pointer is stored: not a virtual destructor). The
 * constructor, inlined in its holder's (FUN_01227740 at 0x1227ad7: 32 zero
 * bytes, then 4), makes the references empty and the int 4. The referenced
 * class is not traced. */
class Value013dd7d0 : public Object016b9108 /* derived name */
{
};

struct Object013dd7d0 { /* derived name */

    Object013dd7d0() : unknown20(4) {}

    ~Object013dd7d0();

    Ref00503fb0<Value013dd7d0> unknown0;  /* +0x0 */
    Ref00503fb0<Value013dd7d0> unknown8;  /* +0x8 */
    Ref00503fb0<Value013dd7d0> unknown10; /* +0x10 */
    Ref00503fb0<Value013dd7d0> unknown18; /* +0x18 */
    int unknown20;                        /* +0x20: 4 from the constructor; not traced */
};

#endif
