/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7880.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_math.h"

extern const Type00503fb0 *D_5946a58; /* derived name */

/* the node's rigid body (the type registered "RigidBodyExt") */
static inline RigidBodyExt *bodyOf(Object016b85e0 *node) /* derived name */
{
    return static_cast<RigidBodyExt *>(node->component(D_5946a58));
}

/* the position's x, y and z set, its w kept: the three sums are formed
 * before the first is stored (0x7a8ada to 0x7a8afd) */
static inline void setPoint(Float4A &position, float x, float y, float z) /* derived name */
{
    position.x = x;
    position.y = y;
    position.z = z;
}

/* the velocity's three lanes by a time */
static inline Vector0077bac0 scaled(const Float4A &velocity, float time) /* derived name */
{
    return Vector0077bac0(velocity.x * time, velocity.y * time, velocity.z * time);
}

/* the offset added to the position's x, y and z */
static inline void moveBy(Float4A &position, const Vector0077bac0 &offset) /* derived name */
{
    setPoint(position, position.x + offset.x, position.y + offset.y, position.z + offset.z);
}

/* the same by an offset's x, y and z */
static inline void moveBy(Float4A &position, const Float4A &offset) /* derived name */
{
    setPoint(position, position.x + offset.x, position.y + offset.y, position.z + offset.z);
}

void RagdollNodeConstraint::move(float time, const Float4A &offset)
{
    position60 = node38.get()->unknown120;
    if (mode == 1) {
        RigidBodyExt *mover = bodyOf(node38.get());
        moveBy(position60, scaled(mover->velocity, time));
    } else if (mode == 2) {
        Object016b85e0 *followed = leader40.get()->first();
        RigidBodyExt *mover = bodyOf(followed);
        moveBy(position60, scaled(mover->velocity, time));
    } else if (mode == 3) {
        moveBy(position60, offset);
    }
}
