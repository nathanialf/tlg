/* src/include/tlg_game_object016d1ee8.h: the class whose vtable is at
 * 0x16d1ee8 (game region; docs/TARGETS.md). The names in quotes are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016D1EE8_H
#define TLG_GAME_OBJECT016D1EE8_H

#include "tlg_game_fieldvector.h"
#include "tlg_game_name.h"
#include "tlg_game_object00cf7fb0.h"

/* derived names: the class whose vtable is at 0x16d1ee8
 * (config/vtables.derived.base.txt), the type registered "PhysicsShapeBox"
 * under "PhysicsShape" (0xe0 bytes, FUN_00cf8500 0xcf8949) with the field
 * record "halfSize" at +0xd0 (kind 7). Its destructors are the ones the
 * linker folded for the classes over Object016b9ba0 (leaf_013b34e0.cpp), so
 * the destructor here is only declared. */
class Object016d1ee8 : public Object016b9ba0 /* derived name */
{
  public:
    /* defined in the class's unit (object016d1ee8.cpp): the creator
     * FUN_00cf8300 calls it at the unit stage and the link inlines it there */
    Object016d1ee8(const Name &name);

    virtual ~Object016d1ee8();

  private:
    u8 unknownc8[0x8];
    /* +0xd0: "halfSize", the kind-7 record; the creator stores it unaligned
     * (`vmovups` at 0xcf848e) and reads it whole, aligned, into the bounds'
     * upper corner (`vmovaps` 0xcf84b8, 0xcf84c0) */
    FieldVector halfSize;
};

#endif
