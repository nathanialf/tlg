/* src/include/tlg_game_object016ba058.h: the class whose vtable is at
 * 0x16ba058, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA058_H
#define TLG_GAME_OBJECT016BA058_H

#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16ba058
 * (config/vtables.derived.base.txt), derived from Object01343880 (slots 5
 * to 8 of its vtable are 0x58a0, 0x1343880 and 0x1af750 twice). No creator
 * makes it alone; its constructor is inlined in the creators of the
 * derived classes (FUN_007a6f20 at 0x7a702d: the base built, +0x28 and
 * +0x30 cleared, the vptr, the four words at +0x34 from one constant (0,
 * 1, 0, 0) and +0x44 cleared, flag bit 0 set, the object added to the
 * holder at +0xc0 of the object the pointer at 0x5938c40 holds,
 * FUN_00d1da80). Its complete destructor FUN_00d157e0 takes it out of that
 * holder again (FUN_00d1dc40) and runs Object016b9108's (the two names);
 * the classes derived from it tail-call it from their own (the files that
 * include this header). FUN_00d15890, slot 1, is the deleting one. Slots 9
 * to 11 are its own empty bodies (0xd15940, 0xd15950, 0xd15960, laid out
 * after its destructors). 0x48 bytes: the derived classes' members start
 * at +0x48. */
class Object016ba058 : public Object01343880 /* derived name */
{
  public:
    virtual ~Object016ba058();

    /* slots 9 to 11: empty; parameters not traced */
    virtual void FUN_00d15940() {}

    virtual void FUN_00d15950() {}

    virtual void FUN_00d15960() {}

    /* +0x34 to +0x47: the constructor's words (0, 1, 0, 0 from one constant
     * at +0x34, 0 at +0x44; a derived creator sets +0x40 to 3, 0x7a70c1);
     * +0x34 is tested for zero by Object016ba0e8's slots 10 and 11
     * (FUN_00d1f5a0, FUN_00d1f5d0); the others' readers not traced */
    int unknown34;
    int unknown38;
    int unknown3c;
    int unknown40;
    int unknown44;
};

#endif
