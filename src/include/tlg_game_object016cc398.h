/* src/include/tlg_game_object016cc398.h: the class whose vtable is at
 * 0x16cc398, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CC398_H
#define TLG_GAME_OBJECT016CC398_H

#include "tlg_game_linkedext.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16cc398
 * (config/vtables.derived.base.txt), over the root class (its slots 2 to 4
 * are the root's, and the root's destructor follows inline in its own: the
 * vptr store, then the two names): the list of its modifiers at +0x38
 * (tlg_game_objectlist.h; the constructor 0xca3bd0 clears its fields and the
 * lock and the int after it), as leaf_00812390.cpp's class holds one, and its own links
 * at +0x28 (0xca3c02 clears them before the vptr): the constructor puts it in
 * the list at +0x120 of the table at +0xf8 of the object at 0x5938c40
 * (0xca3d8e to 0xca3dbb). 0x78 bytes, the
 * type's registered size (ModifierGroup, FUN_00ca4420 at 0xca517f; no field
 * registered). Its destructor is defined inline in the class and is no key
 * function: a file that uses the class emits neither it nor the vtable (the
 * file of the derived 0x8f5760, linked in front of 0xb225a0, has neither), and
 * the classes derived from it with an empty destructor hold its body
 * (0x8f5760; 0xb225a0, whose address this class's vtable holds too). */
class Object016b8d40;

class Object016cc398 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    Object016cc398(const Name &name); /* 0xca3bd0 (leaf_00ca3bd0.cpp) */

    /* the list emptied; its array's block released and the root's destructor
     * follow inline */
    virtual inline ~Object016cc398()
    {
        FUN_013b2e90(&objects38);
    }

    /* slots 5 to 11: 0x40b0 (true) and empty bodies (0x1af750) in this
     * class's vtable; the classes derived from it override some */
    virtual bool slot5(); /* derived name */
    virtual void slot6(); /* derived name; not traced */
    /* slots 7 and 8: an Object016b8d40 of this object's type name added to
     * and taken from the list at +0x38 (0xca34c0 calls slot 7 with the new
     * object in rsi after linking it; 0xca38f0 calls slot 8 with the object
     * being destroyed) */
    virtual void slot7(Object016b8d40 *object); /* derived name */
    virtual void slot8(Object016b8d40 *object); /* derived name */
    virtual void slot9();                       /* derived name */
    virtual void slot10();                      /* derived name */
    virtual void slot11();                      /* derived name; not traced */

    /* +0x38: the list, its array's block at +0x50 released after it is
     * emptied (0xb225bc); its lock at +0x6c */
    ObjectList00ce2900<LinkedExt013b2e90> objects38;

  private:
    /* +0x70: taken by the drawing slots of the classes over this one while
     * the list has objects (0x8f594f, 0x9019ba, 0xcb0f33); its clear is a
     * store of its own (0xca3c56) */
    Lock059458a4 lock70; /* derived name */
    int unknown74;       /* +0x74: zero from the constructor; 2 in FUN_00901750 (0x9017a8) */
};

static_assert(sizeof(Object016cc398) == 0x78, "Object016cc398: the registered size");

#endif
