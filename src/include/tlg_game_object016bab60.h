/* src/include/tlg_game_object016bab60.h: the class of the vtable at
 * 0x16bab60 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00d79f20
 * (leaf_00d79f20.cpp: an empty method) and 0x1af750 again. Its one instance is
 * D_57ac898, constant-initialised (its first word the vtable pointer 0x16bab70,
 * no constructor stores it), the pointer the registration FUN_00d781a0 hands
 * the registry (lea 0x57ac898 at 0xd79d2e, its only reference in the text).
 * The shape of Object016b79a8 (tlg_game_object016b79a8.h). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016BAB60_H
#define TLG_GAME_OBJECT016BAB60_H

class Object016bab60 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void FUN_00d79f20();
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016bab60 D_57ac898;

#endif
