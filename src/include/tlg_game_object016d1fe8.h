/* src/include/tlg_game_object016d1fe8.h: the class whose vtable is at
 * 0x16d1fe8, registered as "PhysicsShapeCylinder" (its type's record at
 * 0x5946d10; game region, docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016D1FE8_H
#define TLG_GAME_OBJECT016D1FE8_H

#include "tlg_game_object00cf7fb0.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d1fe8
 * (config/vtables.derived.base.txt), registered as "PhysicsShapeCylinder"
 * (FUN_00cfa910 at 0xcfb049: 0xe0 bytes, the parent "PhysicsShape", the
 * fields "halfHeight" at +0xc8 and "radius" +0xcc, each of kind 4, a float,
 * and "tesselation" +0xd0, of kind 1, an int), derived from Object016b9ba0
 * with the kind 3. Its constructor is inlined by the link in its creator
 * FUN_00cfa710: the base's part, the vptr, the three fields, then the bounds
 * from +0x90 for a radius and a half height of 1 (0xcfa8a8 to 0xcfa8ce). The
 * slots of its vtable are not traced. */
class Object016d1fe8 : public Object016b9ba0 /* derived name */
{
  public:
    /* defined in the class's own unit (object016d1fe8.cpp): the creator
     * calls it at the unit stage and the link inlines it there */
    Object016d1fe8(const Name &name);

  private:
    float halfHeight; /* +0xc8: "halfHeight" */
    float radius;     /* +0xcc: "radius" */
    int tesselation;  /* +0xd0: "tesselation" */
    u8 unknownd4[0xc];
};

#endif
