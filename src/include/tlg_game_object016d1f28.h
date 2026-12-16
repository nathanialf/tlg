/* src/include/tlg_game_object016d1f28.h: the class whose vtable is at
 * 0x16d1f28, registered as "PhysicsShapeCapsule" (its type's record at
 * 0x5946cc8; game region, docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016D1F28_H
#define TLG_GAME_OBJECT016D1F28_H

#include "tlg_game_object00cf7fb0.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d1f28
 * (config/vtables.derived.base.txt), registered as "PhysicsShapeCapsule"
 * (FUN_00cf8d10 at 0xcf92c7: 0xd0 bytes, the parent "PhysicsShape", the
 * fields "halfHeight" at +0xc8 and "radius" +0xcc, each of kind 4, a float),
 * derived from Object016b9ba0 with the kind 2. Its constructor is inlined
 * by the link in its creator FUN_00cf8af0: the base's part, the vptr, the two fields,
 * then the bounds from +0x90 for a radius and a half height of 1 (the
 * lowest point at +0x90, the highest at +0xa0, each with w 1: 0xcf8c91 to
 * 0xcf8ccd). The slots of its vtable are not traced. */
class Object016d1f28 : public Object016b9ba0 /* derived name */
{
  public:
    /* defined in the class's own unit (object016d1f28.cpp): the creator
     * calls it at the unit stage and the link inlines it there */
    Object016d1f28(const Name &name);

  private:
    float halfHeight; /* +0xc8: "halfHeight" */
    float radius;     /* +0xcc: "radius" */
};

#endif
