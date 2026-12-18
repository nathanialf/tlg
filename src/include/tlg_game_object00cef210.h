/* src/include/tlg_game_object00cef210.h: the base whose vtable is at
 * 0x16b97c8 (game region; docs/TARGETS.md), moved from leaf_00cef210.cpp
 * and leaf_00eab2a0.cpp. Every name here is derived. */
#ifndef TLG_GAME_OBJECT00CEF210_H
#define TLG_GAME_OBJECT00CEF210_H

#include "tlg_types.h"
#include "tlg_game_listslot.h"

class Object00cef210;

/* derived names: what the object is made from (FUN_00ea6700's second
 * argument): it points back to the object at +0xb8 (`mov [r12+0xb8], rbx`
 * at 0xea6ccf), which FUN_013b0910 clears. The other fields are not
 * traced. */
struct Target00ea6700 { /* derived name */
    u8 unknown0[0xb8];
    Object00cef210 *object; /* +0xb8 */
};

/* derived names: a class whose vtable is at 0x16b97c8 (stored by FUN_00cef210
 * FUN_00eab2a0): slot 0, FUN_00cef210, the complete destructor, slot 1,
 * FUN_00cef220, the deleting one (operator delete of the object). The complete
 * destructor stores the vptr and returns: the member's destructor
 * (tlg_game_listslot.h) is defined elsewhere, so the store stays, and the
 * empty call goes after the link. The deleting destructor: dead store
 * elimination drops the vptr store before operator delete. Its target at
 * +0x20 is stored by FUN_00ea6700 (0xea6ccb) with the target's link back. */
class Object00cef210 /* derived name */
{
  public:
    virtual ~Object00cef210();

    /* the target's link and this object's dropped together (0x13b0936) */
    void detach() /* derived name */
    {
        if (target) {
            target->object = 0;
            target = 0;
        }
    }

    ListLink<Object00cef210> slot; /* +0x8 */
    u8 unknown18[0x8];
    Target00ea6700 *target; /* +0x20 */
};

#endif
