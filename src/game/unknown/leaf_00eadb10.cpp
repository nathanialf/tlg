/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be878.h"

/* derived names: the constraint whose id is at +0x8 of the argument disabled
 * in the object's world (hknpWorld::FUN_0004fcf0), then, when the
 * constraint's user data, the body of a Constraint, still has its component,
 * that one marked broken. The classes below are not traced. */
struct Argument00eadb10 { /* derived name */
    u8 unknown0[0x8];
    u32 constraintId; /* +0x8 */
};

struct Object00eadb10 { /* derived name */
    hknpWorld *world;   /* +0x0 */
};

/* The constraint through getConstraint(id): its id is extended in the body,
 * after the world and its storage are loaded (a subscript emits its index
 * first), so the world takes rax after the call and the id rcx, and the
 * arguments' copies follow (the object in rbx, the argument in r14). */
void FUN_00eadb10(Object00eadb10 *self, const Argument00eadb10 *argument) /* derived name */
{
    self->world->FUN_0004fcf0(argument->constraintId);
    Object016be878 *user = reinterpret_cast<Object016be878 *>(
        self->world->constraintManager.getConstraint(argument->constraintId).userData);
    if (user && user->owner())
        user->owner()->broken = 1;
}
