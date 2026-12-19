/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_spring_value.h"

/* derived names: the node FUN_00590420 is given: bit 0 of +0x28 makes the
 * first visit start from the initial value at +0x2c, the stiffness at
 * +0x30, the children at +0x38 */
struct SpringNode590420 { /* derived name */
    u8 unknown0[0x28];
    unsigned flags;     /* +0x28 */
    float initialValue; /* +0x2c */
    float stiffness;    /* +0x30 */
    u8 unknown34[4];
    Node583950 **children; /* +0x38 */
    unsigned count;        /* +0x40 */
};

/* derived names: a handler whose address FUN_00525530 takes (lea at
 * 0x526231): the node's value in the owner's list follows the owner's float
 * as a critically damped spring, one step of the owner's time at a time (a
 * first visit starts at rest, from the initial value when the node says
 * so); each child of the node then dispatches the node it holds at +0x38
 * with the position as the owner's value (type 4). Returns 0. */
// The spring's force is SpringValue590420::force, of another unit (spring_value.cpp) and in line
// only from the link: at this unit's Reassociate it is a call, ranked with the step's stiffness *
// step (both one past the stiffness's load), so the step's product keeps kt first (0x590551), and
// the force's own product keeps its unit's order, the stiffness first (0x590549).
int FUN_00590420(ValueOwner583950 *self, void *arg) /* derived name */
{
    SpringNode590420 *node =
        static_cast<SpringNode590420 *>(static_cast<NamedNode583950 *>(arg)->target);
    SpringValue590420 *spring =
        self->cursor.select(node) ? reinterpret_cast<SpringValue590420 *>(self->currentValue()) : 0;
    u8 *state = self->selectState(node);
    float in = self->floatValue;
    switch (*state) {
    case 0:
        if (node->flags & 1)
            in = node->initialValue;
        spring->position = in;
        spring->target = in;
        spring->stiffness = node->stiffness;
        *state = 1;
        break;
    case 1:
        break;
    default:
        return 0;
    }
    spring->target = in;
    const float position = spring->position;
    const float step = self->timeStep;
    const float stiffness = spring->stiffness;
    const float kt = stiffness * step;
    const float damping = kt + 1.0f;
    spring->velocity = (kt * spring->force(in) + spring->velocity) / (damping * damping);
    const float out = spring->velocity * step + position;
    spring->position = out;
    Node583950 **end = node->children + node->count;
    for (Node583950 **child = node->children; child != end; ++child) {
        Node583950 *next = *child;
        self->valueType = 4;
        self->floatValue = out;
        self->dispatchHeld(next);
    }
    return 0;
}
