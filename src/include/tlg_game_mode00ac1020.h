/* src/include/tlg_game_mode00ac1020.h: a soldier AI mode, the class whose
 * vtable is at 0x16b35a0 (stored by FUN_00abf490), and the record the
 * soldier AI modes hold at +0x8 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_MODE00AC1020_H
#define TLG_GAME_MODE00AC1020_H

#include "tlg_game_component0043c0c0.h"

/* derived names: the record at +0x8 of the soldier AI modes (FUN_00abf490's
 * object, tlg_game_object00abf490.h, as the modes read it): its first field
 * the owner, the soldier's component; its pointer at +0x20 the state
 * FUN_00ac0fa0 returns when the soldier counts more than 2 */
struct Handle00acd950 {       /* derived name */
    Component0043c0c0 *owner; /* +0x0 */
    u8 unknown8[0x18];
    void *unknown20; /* +0x20 */
};

/* derived names: the soldier AI mode whose vtable is at 0x16b35a0: slot 2
 * FUN_00ac0fa0 (leaf_00ac0fa0.cpp), slot 5 FUN_00ac0fe0
 * (leaf_00ac0fe0.cpp), slot 6 FUN_00ac1020 (leaf_00acd950.cpp). Slot 5
 * clears `ready` and `marked`, notes the owner's time in `start` and puts
 * minus infinity in `markedAt`. */
class Mode00ac1020 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */

    Handle00acd950 *unknown8; /* +0x8 */
    u8 unknown10[0x8];
    bool ready;  /* +0x18 */
    bool marked; /* +0x19 */
    u8 unknown1a[0x2];
    float start;    /* +0x1c */
    float markedAt; /* +0x20 */
};

#endif
