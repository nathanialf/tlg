/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: what the launcher at +0x390 holds: its speed at +0x20,
 * negative for the default */
struct Launcher0045e100 { /* derived name */
    u8 unknown0[0x20];
    float speed; /* +0x20 */ /* derived name */
};

/* derived names: an object throwing from its position (+0x50) along its
 * direction (+0x70), with the acceleration its throws fall by (+0x320) and
 * the launcher of its speed (+0x390) */
struct Object0045e100 { /* derived name */
    u8 unknown0[0x50];
    Float4 position; /* +0x50 */ /* derived name */
    u8 unknown60[0x10];
    Float4 direction; /* +0x70 */ /* derived name */
    u8 unknown80[0x2a0];
    Float4 gravity; /* +0x320 */ /* derived name */
    u8 unknown330[0x60];
    const Launcher0045e100 *launcher; /* +0x390 */ /* derived name */
};

/* derived name: the velocity reaching (x, y, z) at `speed` under
 * `gravity`, written to the first argument, its flight time to the second */
void FUN_002a5c30(Float4 &velocity, float *time, const Float4 &gravity, float x, float y, float z,
                  float speed); /* derived name */

/* derived name: the velocity reaching (x, y, z) at a speed not below zero,
 * its flight time unused */
static void aimAt(Float4 &velocity, const Float4 &gravity, float x, float y, float z, float speed)
{
    float time;
    FUN_002a5c30(velocity, &time, gravity, x, y, z, speed > 0.0f ? speed : 0.0f);
}

/* derived name: the velocity of a throw from 1.5 above the object's
 * position: aimed first 1.2 along its direction, then again further along
 * it by 0.6 of the first aim's horizontal share, and raised 0.6 of its
 * vertical share; the speed the launcher's (20 without a launcher or for a
 * negative one), not below zero (aimAt). Callers FUN_004691e0 and FUN_01294f70. */
// NONMATCHING: 63/105, 448 bytes as the base: the flight time a local of the helper (the base's `lea rsi`
// before each call) gives every slot; left: the first aim's loads and products scheduled around the
// spills (the base loads 1.2 after the address `lea`s, px/pz slots swapped), and the raised share's
// product order (the base `aim.y * 0.6` then the inverse, here `0.6 * inverse` first; dividing by the
// length instead gives the same, 62).
void FUN_0045e100(Float4 &velocity, const Object0045e100 *self) /* derived name */
{
    float speed = 20.0f;
    if (self->launcher)
        speed = self->launcher->speed < 0.0f ? 20.0f : self->launcher->speed;
    const float x = self->position.x;
    const float y = self->position.y + 1.5f;
    const float z = self->position.z;
    Float4 aim;
    aimAt(aim, self->gravity, x + 1.2f * self->direction.x, y + 1.2f * self->direction.y,
          z + 1.2f * self->direction.z, speed);
    const float inverse = 1.0f / sqrtf(aim.x * aim.x + aim.y * aim.y + aim.z * aim.z);
    const float aimX = aim.x * inverse;
    const float aimY = aim.y * inverse;
    const float aimZ = aim.z * inverse;
    const float along = sqrtf(aimX * aimX + aimZ * aimZ) * 0.6f + 1.0f;
    const float raised = y + aimY * 0.6f;
    aimAt(velocity, self->gravity, x + along * self->direction.x,
          raised + along * self->direction.y, z + along * self->direction.z, speed);
}
