/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joint_chain.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_simd.h"

/* derived names: the unit's own rotation builder (FUN_010ffe20: an aligned
 * quaternion written through out, from two vectors of the source, its
 * position and the axis FUN_013533f0 gives; the signature of its twins
 * FUN_0108d120, FUN_010f1e40, FUN_0113f050, FUN_011663e0 and FUN_01191070,
 * as leaf_01417b50.cpp declares it too) */
void FUN_010ffe20(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ);

/* derived name: the rotation FUN_010ffe20 builds toward a target, up toward a
 * vector, from a position about an axis (leaf_013fd580.cpp's form) */
static inline Float4A frameRotation(const Float4A &target, const Float4A &vector,
                                    const Float4A &position, Float4 axis) /* derived name */
{
    Vector4Loop rotation;
    FUN_010ffe20(&rotation, &target, &vector, position.x, position.y, position.z, axis.x, axis.y,
                 axis.z);
    Float4A result;
    _mm_store_ps(&result.x, _mm_load_ps(rotation.v));
    return result;
}

static inline Float4A sourceRotation(const JointSource &source) /* derived name */
{
    Float4 axis;
    FUN_013533f0(&axis, &source.rotation);
    return frameRotation(source.target.position, source.unknown40, source.position, axis);
}

/* derived names: resets the current joint from the chain's source: its
 * frames and position copied, its rotation built, its length measured.
 * A copy of FUN_013fd580 (leaf_013fd580.cpp) over its own unit's rotation
 * builder and constants. Called from 0x10f7e98, 0x10f8038, 0x10fd4fb, 0x10fd9ab. */
void FUN_01417e80(JointChain *self) /* derived name */
{
    self->joints[self->current].unknown0 = self->source->unknown0;
    self->joints[self->current].position = self->source->position;
    self->joints[self->current].rotation = sourceRotation(*self->source);
    self->joints[self->current].target = self->source->target;
    self->joints[self->current].reference = self->source->reference;
    self->joints[self->current].length = jointLength(self->joints[self->current]);
}
