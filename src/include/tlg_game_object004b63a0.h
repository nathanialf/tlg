/* src/include/tlg_game_object004b63a0.h: the class slot 9 of the vtable at
 * 0x16aa290 is written over (game region; docs/TARGETS.md). Every name here
 * is derived. It is a soldier's target (tlg_game_component0043c0c0.h's
 * Model00430580, registered "SoldierTarget"): the target's model is tested
 * for its type (0x57d8258) and handed to its check (0xac7e40 to 0xac7e5f),
 * and its node at +0x28, flag at +0x3c and vector at +0x40 are that class's. */
#ifndef TLG_GAME_OBJECT004B63A0_H
#define TLG_GAME_OBJECT004B63A0_H

#include "tlg_types.h"
#include "tlg_game_component0043c0c0.h"
#include "tlg_math.h"
#include "tlg_game_object016b85e0.h"

/* derived names: slot 9 of the vtable at 0x16aa290 (its pointer at 0x16aa2e8;
 * stored by FUN_004b60b0 and FUN_004b6250, no row), written as a free
 * function: copies the vector at +0x40 to +0x60, calls the object's own slot
 * 11 with the vectors at +0x40 and +0x50, then stores in the flag at +0x3c
 * whether the check FUN_004b63e0 fails when asked for (true when not asked).
 * The vectors' meaning and the check are not traced. */
class Object004b63a0 : public Model00430580 /* derived name */
{
  public:
    virtual void slot6();                                    /* derived name; not traced */
    virtual void slot7();                                    /* derived name; not traced */
    virtual void slot8();                                    /* derived name; not traced */
    virtual void slot9();                                    /* derived name; not traced */
    virtual void slot10();                                   /* derived name; not traced */
    virtual void slot11(const Float4A *a, const Float4A *b); /* derived name; not traced */

    /* the node the check looks at, usable when its bit 0 at +0x24 is set
     * (FUN_004b63e0 and FUN_004b65c0: `test byte [rax+0x24], 1`) */
    Object016b85e0 *activeTarget() const /* derived name */
    {
        return target && (target->unknown24 & 1) ? target : 0;
    }

    Float4A unknown50; /* +0x50 */
    Float4A unknown60; /* +0x60 */
    u8 unknown70[0x8];
    /* +0x78: the target's record of the key at 0x57d826c, kept while it is
     * live and the target's (FUN_004b67d0) */
    Ref00503fb0<Object01343880> record78;
};

/* derived name: the check (leaf_004b63e0.cpp) */
bool FUN_004b63e0(Object004b63a0 *self);

/* derived names: the two halves of the check around its turn test (not
 * traced; FUN_004b65c0 takes the node's reader count and looks for a
 * component of the type D_5946a58 points to) */
bool FUN_004b65c0(Object004b63a0 *self);
bool FUN_004b67d0(Object004b63a0 *self);

#endif
