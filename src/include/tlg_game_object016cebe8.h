/* src/include/tlg_game_object016cebe8.h: the class whose vtable is at
 * 0x16cebe8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CEBE8_H
#define TLG_GAME_OBJECT016CEBE8_H

#include "tlg_game_node.h"
#include "tlg_game_decal.h"
#include "tlg_game_object016cec20.h"

/* derived names: the class whose vtable is at 0x16cebe8
 * (config/vtables.derived.base.txt, stored by FUN_00b0c790 FUN_0138f9c0
 * FUN_0138fa70), derived from Decal. 0xa0 bytes (`mov edi,
 * 0xa0` before operator new in the creator). Its own fields are traced
 * where its creator FUN_00b0c790 sets them and its destructor FUN_0138f9c0
 * tears them down.
 * The destructor is implicit: FUN_0138f9c0 and the deleting
 * FUN_0138fa70 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_00b0c790.cpp) emits the vtable
 * with both. The class registered "DecalFootPrint" (0xa0 bytes, parent
 * Decal, "alpha" at +0x94): its creator leaves the record 0x5831528, beside
 * DecalFootPrintDef's 0x5831530 and DecalFootPrintGroup's 0x5831538. */
class Object016cebe8 : public Decal /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, `mov dword [rbx+0x94], 0`,
     * `mov qword [rbx+0x98], 0` (the reference); the base's fields set before
     * the vptr store */
    Object016cebe8(const Name &name) : Decal(name), alpha(0.0f) {}

  public:
    float alpha; /* +0x94: "alpha" (registered, "DecalFootPrint"): zero from the constructor */
    /* +0x98: a counted reference, empty from the constructor, released by
     * the destructor: the footprint's definition, whose flag the group's
     * frame reads (`mov rcx, [rax+0x98]; mov edx, [rcx+0x24]` at 0xb0d279) */
    Ref00503fb0<Object016cec20> definition; /* derived name */
};

#endif
