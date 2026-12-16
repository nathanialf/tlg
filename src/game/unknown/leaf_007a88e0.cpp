/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7880.h"
#include "tlg_math.h"

/* derived names: the component of the type the pointer at 0x5946a58 holds,
 * read for its velocity at +0x130 (FUN_007a88e0) */
struct Mover007a88e0 : Object01343880 { /* derived name */
    u8 unknown34[0xfc];
    Offset016c7880 velocity; /* +0x130 */
};

extern const Type00503fb0 *D_5946a58; /* derived name */

/* the node's component of D_5946a58's type */
static inline Mover007a88e0 *moverOf(Object016b85e0 *node) /* derived name */
{
    return static_cast<Mover007a88e0 *>(node->component(D_5946a58));
}

/* the three floats added to the position's x, y and z */
static inline void moveBy(Float4A &position, float x, float y, float z) /* derived name */
{
    position.x += x;
    position.y += y;
    position.z += z;
}

// NONMATCHING: 48/139 in a module with func_00503fb0.cpp and func_00c14bc0.cpp
// (single-unit isKindOf and the reference's raise stay calls), 593 bytes for
// 561: the mode's tests are the base's 3, 2, 1 with mode 1 written first
// (cookbook 1720; round 1460S). Left: the base adds all three lanes before any
// store, the z add and the three stores shared by the three ways; here each
// lane is stored after its add. The source of the three sums before the
// stores (a vector sum assigned whole without w) is the lead.
void RagdollNodeConstraint::move(float time, const Offset016c7880 *offset)
{
    position60 = node38.get()->unknown120;
    if (mode == 1) {
        Mover007a88e0 *mover = moverOf(node38.get());
        moveBy(position60, mover->velocity.x * time, mover->velocity.y * time,
               mover->velocity.z * time);
    } else if (mode == 2) {
        Object016b85e0 *followed = leader40.get()->first().get();
        Mover007a88e0 *mover = moverOf(followed);
        moveBy(position60, mover->velocity.x * time, mover->velocity.y * time,
               mover->velocity.z * time);
    } else if (mode == 3) {
        moveBy(position60, offset->x, offset->y, offset->z);
    }
}
