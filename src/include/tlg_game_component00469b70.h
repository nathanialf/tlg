/* src/include/tlg_game_component00469b70.h: the component of the type
 * D_57d4a68 points to, as the script function FUN_00469b70 and the lookup
 * FUN_0045cb70 read it (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_COMPONENT00469B70_H
#define TLG_GAME_COMPONENT00469B70_H

#include "tlg_math.h"
#include "tlg_game_counted004b5ff0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a slot of the part at +0x378, 0x28 bytes (leaf_00ad11a0.cpp's
 * Slot057d4a68_378): its index, the object it holds and its state, 2 once
 * ended */
struct Slot00469b70 { /* derived name */
    int index;        /* +0x0 */
    u8 unknown4[0xc];
    AtomicRef0045c470<Counted004b5ff0> held10; /* +0x10 */
    u8 unknown18[0xc];
    int state24; /* +0x24: non-zero while in use, 2 once ended */
};

/* derived names: the part at +0x378 of the component (leaf_00ad11a0.cpp's
 * Part057d4a68_378): the two slots and the slot that ended last */
struct Part00469b70 { /* derived name */
    u8 unknown0[0x50];
    Slot00469b70 slots[2]; /* +0x50 */
    Slot00469b70 *ended;   /* +0xa0 */

    /* the index of the slot that ended last, -1 for none or one not ended */
    int endedIndex() const /* derived name */
    {
        return ended && ended->state24 == 2 ? ended->index : -1;
    }
};

/* derived names: the component of the type D_57d4a68 points to: its
 * position at +0x240, the node at +0x360 and the part at +0x378 */
struct Component00469b70 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x240 - sizeof(Component00503fb0)];
    Float4A position; /* +0x240 */
    u8 unknown250[0x110];
    Object016b85e0 *unknown360; /* +0x360 */
    u8 unknown368[0x10];
    Part00469b70 *part; /* +0x378 */
};

/* derived name: the object of the source held by the part's slot of the
 * ended index, when the source is named `name` (any for 0), of the type
 * D_57d8258 points to, passes its check and is within 0.5 of the component
 * (leaf_0045cb70.cpp) */
Object016b9108 *FUN_0045cb70(Component00469b70 *component, unsigned name);

#endif
