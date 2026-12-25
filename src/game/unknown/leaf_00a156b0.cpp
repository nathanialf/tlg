/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_attachingprojectileext.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b1aa0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_hks.h"

extern const Type00503fb0 *D_5823930; /* derived name: the type "AttachingProjectileExt" */
extern Type00503fb0 *D_5948f08;       /* derived name: the type "SkinMesh" */

void FUN_00c8d550(ArgumentReader00c8c290 *reader,
                  Float2 *value); /* derived name: two floats read */

/* derived name: the script C function "PhysicsAttachProjectileToTriangle" (registered by
 * FUN_001bd010): with exactly four arguments, a projectile's node, a node with a skin mesh, a
 * triangle's index and a point of the triangle, the projectile's component and the mesh are put in
 * a record with the two last; the projectile's node is brought up to date under the world's reader
 * lock and the record appended to the physics' projectiles to attach. Returns 0. FUN_00a15c80
 * does the same from the condor's saved state. */
// NONMATCHING: 859 of 859 bytes, 189 of 194 instructions. Left: 0xa158b9 to 0xa158d1, six
// instructions in another order: the second node's lock address, the first one's read back, the
// argument, the first count's drop, the type and the call in the base; the build reads the first
// address back ahead of the second's lea and drops the count ahead of the argument. The scheduler
// behind the allocator makes the order (its rule for a lock's spilled address)
int FUN_00a156b0(lua_State *state)
{
    if (argumentCount(state) != 4)
        return 0;
    Object016b9108 *first = 0;
    Object016b9108 *second = 0;
    long triangle = 0;
    Float2 point;
    ArgumentReader00c8c290 firstReader(state);
    FUN_00c8c290(&firstReader, &first);
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    ArgumentReader00c8c290 triangleReader(state, 2);
    FUN_00c8d080(&triangleReader, &triangle);
    ArgumentReader00c8c290 pointReader(state, 3);
    FUN_00c8d550(&pointReader, &point);
    /* each object read once (0xa157fd, 0xa15832) and kept over the calls behind it */
    Object016b9108 *projectileNode = first; /* derived name */
    if (!projectileNode || !projectileNode->isKindOf(D_5939080))
        return 0;
    Object016b9108 *meshNode = second; /* derived name */
    if (!meshNode || !meshNode->isKindOf(D_5939080))
        return 0;
    AttachingProjectileExt *projectile = static_cast<AttachingProjectileExt *>(
        static_cast<Object016b85e0 *>(projectileNode)->findComponent(D_5823930));
    Object01343880 *mesh = static_cast<Object016b85e0 *>(meshNode)->findComponent(D_5948f08);
    if (!projectile || !mesh)
        return 0;
    Record009fa810 record;
    record.pair.first = projectile;
    record.pair.second = mesh;
    record.point = point;
    record.triangle = triangle;
    record.unknown1c = 1;
    updateTransform(projectile->node);
    FUN_009fa810(D_57c9390->physics()->held18.get(), record);
    return 0;
}
