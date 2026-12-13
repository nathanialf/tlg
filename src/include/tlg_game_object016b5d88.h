/* src/include/tlg_game_object016b5d88.h: the class whose vtable is at
 * 0x16b5d88 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B5D88_H
#define TLG_GAME_OBJECT016B5D88_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aed28.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16b5d88 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_00b42f60): it stores the vtable, releases its Name at +0x584, then
 * tail-calls its base's destructor (0x83df00). FUN_00b43120, slot 1, is the
 * deleting one. The destructor is the class's key function, so leaf_00b430c0.cpp
 * emits the vtable. The other members are not traced.
 * Registered as "ParticleEventVolume" (regs.txt: 0x590 bytes, parent
 * "Volume", FUN_0092ddb0 0x947e9a); its creator FUN_00b42f60 inlines the
 * constructor after the base's 0x83dcb0. */
class Object016b5d88 : public Object016aed28 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then zero at
     * +0x580 and the empty Name at +0x584 (one eight-byte store) */
    Object016b5d88(const Name &name) : Object016aed28(name), usageType(0) {}

    virtual ~Object016b5d88();

  private:
    int usageType; /* +0x580: "UsageType" */
    Name usage;    /* +0x584: "Usage" */
};

extern Type00503fb0 *D_58333f8; /* derived name: the type of Object016b5d88 */

#endif
