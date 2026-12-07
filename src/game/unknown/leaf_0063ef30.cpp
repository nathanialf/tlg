/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

#include "tlg_game_gamecamera.h"
#include "tlg_game_joints0148a5e0.h"

#include <algorithm>

/* derived name: whether a float's bits are a NaN's (the exponent all ones and
 * the mantissa not zero; the exponent tested first), as leaf_00aff4d0.cpp's */
static inline bool isNaN(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    return (bits.u & 0x7f800000) == 0x7f800000 && (bits.u & 0x7fffff) != 0;
}

static const float PI = 3.14159265f;          /* derived name */
static const float TWO_PI = 6.28318531f;      /* derived name */
static const float INV_TWO_PI = 0.159154943f; /* derived name */
static const float DEGREES = 57.2957795f;     /* derived name: degrees in a radian */
static const float RADIANS = 0.0174532925f;   /* derived name: radians in a degree */

/* derived names: the camera's angle (+0x31c0) kept between the settings'
 * angle (+0x2c, in degrees) and its limit (+0x31c8); when the settings' bit 1
 * is set and the vector at +0x24b0 is longer than the length at +0xe4 of the
 * object at +0x60, the angle first moves with the pitch of the direction at
 * +0x24c0 (asinf of its y, negated), less as the direction's heading turns
 * away from the frame's (+0x2244), or becomes the pitch negated past 75
 * degrees */
// NONMATCHING: 4/119 (single unit), 520 bytes for 579, two compiles: the base keeps the angle
// (+0x31c0) and the limit (+0x31c8) in stack slots under the canary (sspstrong) and picks the
// limit or the angle by address (`lea rax, [rbp-0x28]; lea rcx, [rbp-0x24]; cmovb rcx, rax`), the
// angle stored back after its update: a reference select SROA could not take apart (a select
// whose user is not a load); std::min here and a reference clamp (tlg_game_speed.h's clampTo,
// both tests by reference) are both promoted.
float FUN_0063ef30(GameCamera *camera) /* derived name */
{
    const Settings0067eb60 *settings = camera->settings20e0;
    const float limit = camera->unknown31c0[2];
    const float least = settings->angle2c * RADIANS;
    float angle = camera->unknown31c0[0];
    if (settings->flags0 & 2) {
        const float *offset = &camera->unknown2490[8];
        const float length =
            sqrtf(offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2]);
        if (length > camera->reference60.get()->unknowne4) {
            const float *direction = &camera->unknown2490[12];
            const float pitch = asinf(std::max(-1.0f, std::min(-direction[1], 1.0f)));
            float heading = atan2f(direction[0], direction[2]) - camera->frame2240.unknown0.y;
            if (isNaN(heading)) {
                heading = 0.0f;
            } else {
                heading -= static_cast<float>(static_cast<int>(heading * INV_TWO_PI)) * TWO_PI;
                while (heading > PI)
                    heading -= TWO_PI;
                while (heading < -PI)
                    heading += TWO_PI;
            }
            if (fabsf(pitch * DEGREES) > 75.0f)
                angle = -pitch;
            else
                angle += (1.0f - fabsf(heading) * (2.0f / PI)) * pitch;
        }
    }
    if (angle < least)
        return least;
    return std::min(angle, limit);
}
