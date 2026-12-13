/* src/include/tlg_game_object016b7b10.h: the class of the vtable at
 * 0x16b7b10 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00be6d90
 * (leaf_00be6d90.cpp) and 0x1af750 again. Its one instance is D_17ac758,
 * constant-initialised (its first word the vtable pointer 0x16b7b20, no
 * constructor stores it), the pointer AnimationExt's registration hands
 * the registry (lea 0x17ac758 at 0xbe6b99, FUN_00be6470, its only
 * reference in the text). The shape of Object016b79a8
 * (tlg_game_object016b79a8.h). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7B10_H
#define TLG_GAME_OBJECT016B7B10_H

class Target00be6d90; /* leaf_00be6d90.cpp */

class Object016b7b10 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void FUN_00be6d90(Target00be6d90 *target);
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016b7b10 D_17ac758;

#endif
