/* src/include/tlg_game_object016d20e0.h: the class whose vtable is at 0x16d20e0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D20E0_H
#define TLG_GAME_OBJECT016D20E0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16d20e0
 * (config/vtables.derived.base.txt, stored by FUN_00d0ae60 and its
 * destructor 0x13b3ae0), derived from Object016b9108: its slots 2 to 4 are
 * the base's, slots 5 and 6 zero in the vtable, slots 7 (FUN_013b55b0) and
 * 8 (FUN_013b5610) its own (declared; their bodies are not written here).
 * Its type registers as "PostProcessSettings" (FUN_00d00e40 at 0xd0acac:
 * 0x300 bytes, the root as its parent), made by the creator FUN_00d00ce0
 * through the constructor FUN_00d0ae60, whose vptr store is the object's
 * last: the class is not abstract. Slots 5 and 6 are 0 in the file with no
 * dynamic relocation (0x16d2118, 0x16d2120), where a pure slot has one that
 * names __cxa_pure_virtual (docs/DECISIONS.md, the merges' proof); they are
 * declared as the class's own, their bodies not traced.
 * The destructor is Object016a8b00's (tlg_game_object016a8b00.h) with its
 * four counted references 0xc8 bytes further on (+0x148, +0x140, +0x108,
 * +0x100); slot 0 of the vtable is the tail call to it (0x13b3ab0,
 * leaf_013b3ab0.cpp). The rest is not traced. */
class Object016d20e0 : public Object016b9108 /* derived name */
{
  public:
    Object016d20e0(const Name &name); /* FUN_00d0ae60, not written */
    virtual ~Object016d20e0();
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; FUN_013b55b0, not traced */
    virtual void slot8(); /* derived name; FUN_013b5610, not traced */

  private:
    u8 unknown24[0xdc];
    /* +0x100, +0x108, +0x140, +0x148: counted references, released by the
     * destructor (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the
     * count dropped) */
    Ref00503fb0<Object016b9108> held100;
    Ref00503fb0<Object016b9108> held108;
    u8 unknown110[0x30];
    Ref00503fb0<Object016b9108> held140;
    Ref00503fb0<Object016b9108> held148;
    u8 unknown150[0x1b0]; /* to 0x300, the registered size; not traced */
};

#endif
