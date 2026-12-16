/* src/include/tlg_game_object016b7a90.h: the class of the vtable at
 * 0x16b7a90 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00be60e0
 * (leaf_00be60e0.cpp: the argument passed on to FUN_00be60f0) and 0x1af750 again. Its one instance is
 * D_17ac750, constant-initialised (its first word the vtable pointer 0x16b7aa0,
 * no constructor stores it), the pointer the registration FUN_00be58a0 hands
 * the registry (lea 0x17ac750 at 0xbe5ee7, its only reference in the text).
 * The shape of Object016b79a8 (tlg_game_object016b79a8.h). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016B7A90_H
#define TLG_GAME_OBJECT016B7A90_H

class Object016b7a90 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void FUN_00be60e0(void *argument);
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016b7a90 D_17ac750;

#endif
