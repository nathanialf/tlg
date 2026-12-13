/* src/include/tlg_game_object016b79a8.h: the class of the vtable at
 * 0x16b79a8 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00be1970
 * (leaf_00be1970.cpp) and 0x1af750 again. Its one instance is D_17ac748,
 * constant-initialised (its first word the vtable pointer 0x16b79b8, no
 * constructor stores it), the pointer AnimationDataBind's registration
 * hands the registry (lea 0x17ac748 at 0xbe177a, FUN_00be1050, its only
 * reference in the text). Its neighbours 0x17ac740, 0x17ac750, 0x17ac758
 * are objects of the same shape (slot 1 FUN_00b85030, FUN_00be60e0,
 * FUN_00be6d90) for other registrations. Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B79A8_H
#define TLG_GAME_OBJECT016B79A8_H

class Target00be1970; /* leaf_00be1970.cpp */

class Object016b79a8 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void FUN_00be1970(Target00be1970 *target);
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016b79a8 D_17ac748;

#endif
