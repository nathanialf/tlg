/* src/include/tlg_game_object00cef2a0.h: the base whose vtable is at
 * 0x16b9880 (game region; docs/TARGETS.md), moved from leaf_00cef2a0.cpp
 * and leaf_00eb17d0.cpp. Every name here is derived. */
#ifndef TLG_GAME_OBJECT00CEF2A0_H
#define TLG_GAME_OBJECT00CEF2A0_H

#include "tlg_types.h"
#include "tlg_game_listslot.h"

class Object00cef2a0;

/* derived names: what the object is made from (FUN_00ea7260's): it points
 * back to the object at +0x40 (`mov [r15+0x40], rbx` at 0xea7ac8), which
 * FUN_013b0780 clears. The other fields are not traced. */
struct Target00ea7260 { /* derived name */
    u8 unknown0[0x40];
    Object00cef2a0 *object; /* +0x40 */
};

/* derived names: a class whose vtable is at 0x16b9880 (stored by FUN_00cef2a0
 * FUN_00eb17d0): slot 0, FUN_00cef2a0, the complete destructor, slot 1,
 * FUN_00cef2b0, the deleting one (operator delete of the object). The complete
 * destructor stores the vptr and returns: the member's destructor
 * (tlg_game_listslot.h) is defined elsewhere, so the store stays, and the
 * empty call goes after the link. The deleting destructor: dead store
 * elimination drops the vptr store before operator delete. Its target at
 * +0x20 is stored by FUN_00ea7260 (0xea7ac4) with the target's link back. */
class Object00cef2a0 /* derived name */
{
  public:
    virtual ~Object00cef2a0();

    /* the target's link and this object's dropped together (0x13b07a6) */
    void detach() /* derived name */
    {
        if (target) {
            target->object = 0;
            target = 0;
        }
    }

    ListLink<Object00cef2a0> slot; /* +0x8 */
    u8 unknown18[0x8];
    Target00ea7260 *target; /* +0x20 */
};

#endif
