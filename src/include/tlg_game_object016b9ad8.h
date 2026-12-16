/* src/include/tlg_game_object016b9ad8.h: the class of the vtable at
 * 0x16b9ad8 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00cf6380
 * (leaf_00cf6380.cpp: the resource set up) and 0x1af750 again. Its one instance is
 * D_17ac810, constant-initialised (its first word the vtable pointer 0x16b9ae8,
 * no constructor stores it), the pointer the registration FUN_00cf5df0 hands
 * the registry (lea 0x17ac810 at 0xcf618e, its only reference in the text).
 * The shape of Object016b79a8 (tlg_game_object016b79a8.h). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016B9AD8_H
#define TLG_GAME_OBJECT016B9AD8_H

class Object016b9b20; /* leaf_00cf6380.cpp */

class Object016b9ad8 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    /* derived name: FUN_00cf6380 (leaf_00cf6380.cpp), written there as a
     * function of its own: FUN_00cfe210 calls it directly with its own
     * first argument */
    virtual void slot1(Object016b9b20 *resource);
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016b9ad8 D_17ac810;

#endif
