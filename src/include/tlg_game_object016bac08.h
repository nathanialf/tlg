/* src/include/tlg_game_object016bac08.h: the class of the vtable at
 * 0x16bac08 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00d7ee10
 * (leaf_00d7ee10.cpp) and 0x1af750 again. Its one instance is D_57ac8a0,
 * constant-initialised (its first word the vtable pointer 0x16bac18, no
 * constructor stores it), the pointer the registration FUN_00d7cdd0 hands
 * the registry (lea 0x57ac8a0 at 0xd7db04, its only reference in the
 * text). The shape of Object016b79a8 (tlg_game_object016b79a8.h). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016BAC08_H
#define TLG_GAME_OBJECT016BAC08_H

struct Target00d7ee10; /* leaf_00d7ee10.cpp */

class Object016bac08 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void FUN_00d7ee10(Target00d7ee10 *target);
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016bac08 D_57ac8a0;

#endif
