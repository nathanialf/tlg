/* src/include/tlg_game_object016d20a0.h: the class whose vtable is at
 * 0x16d20a0 (game region; docs/TARGETS.md). The names in quotes are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016D20A0_H
#define TLG_GAME_OBJECT016D20A0_H

#include "tlg_game_name.h"
#include "tlg_game_object00cf7fb0.h"

/* derived names: the class whose vtable is at 0x16d20a0
 * (config/vtables.derived.base.txt), the type registered
 * "PhysicsShapeSphere" under "PhysicsShape" (0xd0 bytes, FUN_00cfe520
 * 0xcfe969) with the field record "radius" at +0xc8. Its destructors are
 * the ones the linker folded for the classes over Object016b9ba0
 * (leaf_013b34e0.cpp: slots 0 and 1 are 0x13b34e0 and 0xcf8100), so the
 * destructor here is only declared. */
class Object016d20a0 : public Object016b9ba0 /* derived name */
{
  public:
    /* defined in the class's unit (object016d20a0.cpp): the creator
     * FUN_00cfe310 calls it at the unit stage and the link inlines it there
     * (the base's two origins one 32-byte store at +0x40, 0xcfe444) */
    Object016d20a0(const Name &name);

    virtual ~Object016d20a0();

  private:
    float radius; /* +0xc8: "radius" */
};

#endif
