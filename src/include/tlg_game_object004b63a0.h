/* src/include/tlg_game_object004b63a0.h: the class slot 9 of the vtable at
 * 0x16aa290 is written over (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT004B63A0_H
#define TLG_GAME_OBJECT004B63A0_H

#include "tlg_types.h"
#include "tlg_simd.h"
#include "tlg_game_object016b85e0.h"

struct Record002a45c0; /* derived name: leaf_004b67d0.cpp */

/* derived names: slot 9 of the vtable at 0x16aa290 (its pointer at 0x16aa2e8;
 * stored by FUN_004b60b0 and FUN_004b6250, no row), written as a free
 * function: copies the vector at +0x40 to +0x60, calls the object's own slot
 * 11 with the vectors at +0x40 and +0x50, then stores in the flag at +0x3c
 * whether the check FUN_004b63e0 fails when asked for (true when not asked).
 * The vectors' meaning and the check are not traced. */
class Object004b63a0 /* derived name */
{
  public:
    virtual void slot0();                              /* derived name; not traced */
    virtual void slot1();                              /* derived name; not traced */
    virtual void slot2();                              /* derived name; not traced */
    virtual void slot3();                              /* derived name; not traced */
    virtual void slot4();                              /* derived name; not traced */
    virtual void slot5();                              /* derived name; not traced */
    virtual void slot6();                              /* derived name; not traced */
    virtual void slot7();                              /* derived name; not traced */
    virtual void slot8();                              /* derived name; not traced */
    virtual void slot9();                              /* derived name; not traced */
    virtual void slot10();                             /* derived name; not traced */
    virtual void slot11(const Vec4 *a, const Vec4 *b); /* derived name; not traced */

    /* the node the check looks at, usable when its bit 0 at +0x24 is set
     * (FUN_004b63e0 and FUN_004b65c0: `test byte [rax+0x24], 1`) */
    Object016b85e0 *activeTarget() const /* derived name */
    {
        return target && (target->unknown24 & 1) ? target : 0;
    }

    u8 unknown8[0x20];
    Object016b85e0 *target; /* +0x28 (derived name) */
    u8 unknown30[0xc];
    bool unknown3c; /* +0x3c */
    u8 unknown3d[3];
    Vec4 unknown40; /* +0x40 */
    Vec4 unknown50; /* +0x50 */
    Vec4 unknown60; /* +0x60 */
    u8 unknown70[0x8];
    /* +0x78: the target's record of the key at 0x57d826c, kept while it is
     * live and the target's (FUN_004b67d0) */
    Ref00503fb0<Record002a45c0> record78;
};

/* derived name: the check (leaf_004b63e0.cpp) */
bool FUN_004b63e0(Object004b63a0 *self);

/* derived names: the two halves of the check around its turn test (not
 * traced; FUN_004b65c0 takes the node's reader count and looks for a
 * component of the type D_5946a58 points to) */
bool FUN_004b65c0(Object004b63a0 *self);
bool FUN_004b67d0(Object004b63a0 *self);

#endif
