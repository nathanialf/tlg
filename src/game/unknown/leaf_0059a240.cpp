/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_stacks00c09610.h"

void FUN_0134ab60(Float4A *angles, const Float4A *rotation);     /* derived name */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* derived names: the node FUN_0059a040 queues this call with: bits 0 to 2 of
 * the word at +0x2c scale the rotation's angles, bits 3 to 5 the vector's
 * lanes */
struct Node0059a240 { /* derived name */
    u8 unknown0[0x2c];
    unsigned flags; /* +0x2c */
};

/* derived names: a call run on the machine (tlg_game_stacks00c09610.h),
 * queued by FUN_0059a040 with a node and its value: the top rotation and the
 * top vector taken off and put back scaled by the value, the rotation's x, y
 * and z angles (FUN_0134ab60, then FUN_0020c3b0 builds it again) where bits
 * 0, 1 and 2 of the node's flags are set, the vector's x, y and z where bits
 * 3, 4 and 5 are. Returns 0. */
// NONMATCHING: 83/116, 515 bytes for 519 (round 1520B, four compiles): the scales are the base's
// (each `1.0f` unless its bit is set: the if form, the base's `je` over the reload of the value)
// and computed before the pushes; left: the popped vector's four lanes take their spill slots in
// another order (the base: x at rbp-0x64, w -0x60, z -0x5c, y -0x58; here y, x, w, z), so the
// base reloads y on its own and multiplies z by its scale with the lane first (written either
// way round the build is the same: InstCombine's order)
int FUN_0059a240(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    const Node0059a240 *node = static_cast<const Node0059a240 *>(arguments->node);
    const float scale = *static_cast<const float *>(arguments->value);
    Float4A rotation = self->popRotation();
    const Float4A vector = self->popVector();
    const unsigned flags = node->flags;
    Float4A angles;
    FUN_0134ab60(&angles, &rotation);
    float angleX = 1.0f;
    if (flags & 1)
        angleX = scale;
    float angleY = 1.0f;
    if (flags & 2)
        angleY = scale;
    float angleZ = 1.0f;
    if (flags & 4)
        angleZ = scale;
    FUN_0020c3b0(&rotation, angles.x * angleX, angles.y * angleY, angles.z * angleZ);
    float x = 1.0f;
    if (flags & 8)
        x = scale;
    float y = 1.0f;
    if (flags & 0x10)
        y = scale;
    float z = 1.0f;
    if (flags & 0x20)
        z = scale;
    self->pushRotation(rotation);
    self->pushVector(Float4A(vector.x * x, vector.y * y, vector.z * z, vector.w));
    return 0;
}
