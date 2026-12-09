/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_electricitylocator.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_581b260; /* derived name: ElectricityLocator's type */
extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern const Name D_57d6b70;          /* derived name */
extern const char D_15c9d96[11];

/* derived names: a node let go of (FUN_00ac5030): its electricity locator
 * given the name at 0x57d6b70 as its locator's and marked (flag 1); then,
 * unless the node hangs from a parent named "jt_AttachA", its rigid body put
 * back: the field at +0xac to 1, the target filter to 0xb9001b and the
 * gravity factor to 1, each change marked in the component's flags */
void FUN_0048f5e0(Object016b85e0 *node) /* derived name */
{
    ElectricityLocator *locator =
        static_cast<ElectricityLocator *>(node->componentInLine(D_581b260));
    if (locator) {
        locator->locatorName = D_57d6b70;
        locator->flags |= 1;
    }
    if (!node || !node->parent || !(node->parent->name210 == Name(D_15c9d96, false))) {
        RigidBodyExt *body = static_cast<RigidBodyExt *>(node->componentInLine(D_5946a58));
        if (body) {
            if (body->unknownac != 1) {
                body->unknownac = 1;
                body->flags |= 0x10;
            }
            if (body->targetFilter != 0xb9001b) {
                body->targetFilter = 0xb9001b;
                body->flags |= 4;
            }
            if (fabsf(body->gravityFactor - 1.0f) > 0.0001f) {
                body->gravityFactor = 1.0f;
                body->flags |= 2;
            }
        }
    }
}
