/* src/include/tlg_game_object016aa0d0.h: a soldier's target, the class whose
 * vtable is at 0x16aa0d0, registered as "SoldierTarget" (FUN_00490100 at
 * 0x4969bf, 0x60 bytes, its field "Entity" at +0x28), the base of the
 * player's, the condor's, the item's and the capture door's (game region;
 * docs/TARGETS.md). The other names here are derived. */
#ifndef TLG_GAME_OBJECT016AA0D0_H
#define TLG_GAME_OBJECT016AA0D0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object016b85e0.h"

/* The vtable is stored by FUN_004af700, FUN_004af8a0, FUN_004b16e0 and
 * FUN_004b7d80 (config/vtables.derived.base.txt); slots 2 to 4 are the
 * root's, slots 5 to 11 its own. When a target answers slot 5 and its
 * component is hidden (its own byte at +0x3c, or bit 0 of the component's
 * "Flags"), it is not shown (FUN_00430580). */
class SoldierTarget : public Object016b9108
{
  public:
    /* defined in func_004b0100.cpp, whose VECTOR_Z it copies to +0x50; in
     * line in the creators (FUN_004af700, FUN_004b60b0, FUN_004b0570) and in
     * the constructors of SoldierTargetCondor and SoldierTargetPlayer, which are other
     * files' and read the same copy at 0x57d7870 */
    SoldierTarget(const Name &name);

    virtual ~SoldierTarget();
    /* slot 5, FUN_004afa60: whether the object held at +0x28 has bit 0 of
     * its flags without bit 7 (and, with bit 6, a non-zero int at +0x48)
     * and the source held at +0x30 has bit 0 of its byte at +0x5c clear and
     * a non-zero int at +0x30 */
    virtual bool slot5() const; /* derived name */
    virtual void slot6();       /* derived name; FUN_000042d0, not traced */
    /* slot 7, FUN_004b00f0: a count of points, none here (4 in
     * SoldierTargetCondor, 1 in SoldierTargetPlayer) */
    virtual int slot7() const; /* derived name */
    /* slot 8, FUN_004b00a0: the point of an index, here the position at
     * +0x40 moved by 0.2 of the y axis (its w kept), whatever
     * the index; returned through the hidden pointer (Float4) */
    virtual Float4 slot8(int index) const; /* derived name */

    /* FUN_004afab0 (leaf_004afab0.cpp): the node held at +0x28; the source
     * at +0x30 is its first component of the type D_581b510 points to whose
     * name is D_57d788c, and +0x38 the table's value for its kind (-1
     * without one) */
    void setNode(Object016b85e0 *node); /* derived name */
    /* FUN_004afdb0 (leaf_004afdb0.cpp): the component and its node held; a
     * negative kind is the table's value for the component's "SubType",
     * when the table has one */
    void setComponent(GameObjectExt *source, int value); /* derived name */

    /* whether it hides: slot 5 answers, the component is there, and its own
     * byte or bit 0 of the component's "Flags" is set. In line at every site
     * (SoldierTargetInfo::shown(), FUN_004b65c0, FUN_004b5960) and with no
     * copy of its own in the executable; in func_004b0100.cpp, this class's
     * file: the callers' branches on its answer are laid as those on another
     * file's function are (0xabfdd8, 0x463bdc) */
    bool isHiding() const; /* derived name */
    virtual void slot9();  /* derived name; FUN_004aff80 (leaf_004aff80.cpp) */
    virtual void slot10(); /* derived name; FUN_004affa0, empty */
    /* slot 11, FUN_004affb0 (leaf_004affb0.cpp): the position and the
     * direction brought up to date; slot 9 hands it the addresses of
     * position and direction (FUN_004aff80) */
    virtual void slot11(Float4A *position, Float4A *facing); /* derived names */

    u8 unknown24[0x4];
    /* +0x28: "Entity", the node; released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b85e0> entity;
    /* +0x30: the node's component, as the scripts name it by its "SubType"
     * (+0x58, FUN_004b5960); released as the node is */
    AtomicRef0045c470<GameObjectExt> component;
    int kind; /* +0x38: -1 from the constructor; 9 and 10 the soldier climbs for (FUN_00ac7c90) */
    bool hidden;       /* +0x3c: false from the constructor */
    Float4A position;  /* +0x40: zero from the constructor; the position slot 8 moves */
    Float4A direction; /* +0x50: the z axis from the constructor, slot 11's heading */
};

#endif
