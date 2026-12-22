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
 * vptr store, then the two names): a list at +0x38, as
 * leaf_00812390.cpp's class holds; the rest is not traced. Its destructor is
 * inline (below): the class has no key function, so a unit that stores its
 * vtable emits the vtable and both destructors (0xb225a0, 0xb22670), and the
 * classes derived from it with an empty destructor hold its body
 * (0x8f5760). */
class Object016b8d40;

class Object016cc398 : public Object016b9108 /* derived name */
{
  public:
    Object016cc398(const Name &name); /* FUN_00ca3bd0, not written */
    virtual ~Object016cc398();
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

  private:
    u8 unknown24[0x14];

  public:
    /* +0x38: the list, its array's block at +0x50 released after it is
     * emptied (0xb225bc); its lock at +0x6c */
    ObjectList00ce2900<LinkedExt013b2e90> objects38;

  private:
    /* +0x58 to +0x78, the type's registered size (ModifierGroup, 0x78 bytes, FUN_00ca4420 at
     * 0xca517f; no field registered here): the constructor 0xca3bd0 clears a qword at +0x58,
     * stores the heap index at +0x60 and clears the five ints from +0x64: the array's and the
     * list's, then two not traced */
    u8 unknown70[0x8];
};

/* derived names: the complete destructor: FUN_013b2e90 on the list, its
 * array's block released, then the root's destructor inline */
inline Object016cc398::~Object016cc398()
{
    FUN_013b2e90(&objects38);
}

#endif
