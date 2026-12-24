/* src/include/tlg_game_physicsshapemesh.h: the physics shape made of a
 * renderable's mesh (game region; docs/TARGETS.md). The class and field
 * names are the registration's; the other names are derived. */
#ifndef TLG_GAME_PHYSICSSHAPEMESH_H
#define TLG_GAME_PHYSICSSHAPEMESH_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9b20.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_renderable008f3650.h"

/* "PhysicsShapeMesh" (FUN_00cfbc40 at 0xcfc232, the type D_5946d30, 0xe0
 * bytes): its "RenderExt" at +0xd0, set by compare-and-swap (0x13b1d6f to
 * 0x13b1da2), and its "ConvexMeshParams" at +0xd8 (not traced) */
class PhysicsShapeMesh : public PhysicsShape
{
  public:
    /* +0xc8: derived name; the mesh FUN_00cfcfe0 makes of the renderable's */
    AtomicRef0045c470<Object016b9b20> meshBuffer;
    AtomicRef0045c470<Renderable008f3650> RenderExt; /* +0xd0 */
    u8 ConvexMeshParams[0x8];                        /* +0xd8 */
};

static_assert(__builtin_offsetof(PhysicsShapeMesh, RenderExt) == 0xd0 &&
                  sizeof(PhysicsShapeMesh) == 0xe0,
              "PhysicsShapeMesh's registered offset and size");

#endif
