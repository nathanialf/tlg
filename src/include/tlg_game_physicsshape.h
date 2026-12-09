/* src/include/tlg_game_physicsshape.h: the physics shapes the executable
 * registers (game region; docs/TARGETS.md). The class and field names are
 * the registrations' (facts); the other names are derived. */
#ifndef TLG_GAME_PHYSICSSHAPE_H
#define TLG_GAME_PHYSICSSHAPE_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* "PhysicsShape" (FUN_00cf67f0 registers it at 0xcf7df9, the type D_5946c48,
 * 0xd0 bytes): its fields from +0x40 (translation, rotation, scale and on)
 * are not traced. The shapes over it put their own fields from +0xc8. */
class PhysicsShape : public Object016b9108
{
    u8 unknown24[0xa4];
};

/* "PhysicsShapeSphere" (FUN_00cfe520 at 0xcfe969, the type D_5946d70, 0xd0
 * bytes): its "radius" at +0xc8. A camera's Object016cb318 holds one at
 * +0x1e0 (tlg_game_object0135e680.h) */
class PhysicsShapeSphere : public PhysicsShape
{
  public:
    float radius; /* +0xc8 */
};

static_assert(__builtin_offsetof(PhysicsShapeSphere, radius) == 0xc8 &&
                  sizeof(PhysicsShapeSphere) == 0xd0,
              "PhysicsShapeSphere's registered offset and size");

#endif
