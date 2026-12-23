/* src/include/tlg_game_object016a8688.h: the class whose vtable is at
 * 0x16a8688 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8688_H
#define TLG_GAME_OBJECT016A8688_H

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a8688
 * (config/vtables.derived.base.txt, stored by FUN_00332b80 FUN_00332fe0), derived from
 * Object016b9108: its slots 2 to 4 are the base's.
 * Its own fields are traced only where its destructor FUN_00332fe0 tears them
 * down (the counted references at +0x38, +0x30, +0x28); the rest are not traced. */
class Object016a8688 : public Object016b9108 /* derived name */
{
  public:
    Object016a8688(const Name &name); /* FUN_00332b80 */
    virtual ~Object016a8688();

    /* derived name: the node named by the string at 0x15cb414 taken into
     * +0x28 when none is held, then that node's first component of the type
     * D_5814678 points to taken into +0x30 when none is held there; the
     * constructor calls it after clearing the fields */
    void FUN_00332d10();

    /* derived name: the first two references emptied by exchange, the fields
     * at +0x40 cleared, FUN_00332d10 called and the int at +0x5c cleared. In
     * line in the constructor (0x332bd0 to 0x332cfe) and in FUN_00301810, on
     * the object that one holds at +0x740 (0x301a92 to 0x301bd0) */
    void reset()
    {
        held28.clear();
        held30.clear();
        for (int i = 0; i < 4; ++i)
            unknown40[i] = 0;
        unknown50 = 0;
        FUN_00332d10();
        unknown5c = 0;
    }

  private:
    u8 unknown24[0x4];
    /* +0x28: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped); the
     * constructor empties it by exchange (`lock cmpxchg` at 0x332bd6); it
     * holds a scene node (FUN_00332d10 takes its reader lock at +0x30 and
     * reads its components at +0x58) */
    AtomicRef0045c470<Object016b85e0> held28;
    /* +0x30: the same (`lock cmpxchg` at 0x332c66) */
    AtomicRef0045c470<Object016b9108> held30;
    /* +0x38: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held38;
    int unknown40[4]; /* +0x40: cleared by reset() */
    int unknown50;    /* +0x50: the same */
    u8 pad54[0x4];
    /* +0x58: the creation lock's class: FUN_00301ea0 takes it with that
     * lock's wait before it reads what +0x30 holds (`lock cmpxchg [r15+0x58],
     * r14d` at 0x303c05, the 100000 ns timer at 0x303c20; the object is the
     * one it hands to FUN_00332d10 at 0x303ad0); made free by the
     * constructor (0x332bb9) */
    Lock059458a4 lock;
    int unknown5c; /* +0x5c: zero after FUN_00332d10 in reset() */
};

#endif
