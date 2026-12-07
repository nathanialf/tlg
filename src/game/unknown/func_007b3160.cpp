/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object007b2d50.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_007b3160 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5819250(D_15cb5dd, false);
Name D_5819254(D_15cb5e6, false);

/* derived name: lane by lane, `a`'s where `value` is under the limit's lane,
 * else `b`'s (func_00470450.cpp's) */
static inline Vector4 selectBelow(float value, const Vector4 &limit, const Vector4 &a,
                                  const Vector4 &b)
{
    Vector4 result;
    for (int i = 0; i < 4; ++i)
        lane(result.v, i) = value < lane(limit.v, i) ? lane(a.v, i) : lane(b.v, i);
    return result;
}

/* derived name: slot 13 of the vtable at 0x16adf60: unless the amount is
 * 0.00001 or more with the int at +0x30 set and the one at +0xe0 clear (the
 * receiver at +0xe8 then drained, FUN_01367fa0), once per mark at +0xf0 the
 * rotation at +0x100 made unit (VECTOR_W where its length is under
 * VECTOR_EPSILON's lane) and the two vectors handed to the node's source
 * component, slot 11's reverse (leaf_007b2d50.cpp) */
// NONMATCHING: 5/130, 505 bytes for 535 (two compiles). The length, its estimate and the scale
// are the base's; the four selects are SLP's one compare with the whole of VECTOR_EPSILON and a
// blend (`vcmpltps; vblendvps`), where the base keeps four branches, each lane loaded through a
// pointer chosen between VECTOR_W and a stack copy of the scaled vector (`lea rcx, [rbp-0x40]`,
// the stack guard with it): the scaled vector is not promoted there. The copies to the component
// are `vmovaps` in the base (+0x170 known 16-aligned) where slot 11's matched loads need Float4.
// An unaligned vector load of the rotation (`_mm_loadu_ps`, the base's `vmovups`) was worse.
void FUN_007b2f40(Object007b2d50 *self, float amount) /* derived name */
{
    if (self->unknown30 == 0 || fabsf(amount) < 0.00001f || self->unknowne0 != 0) {
        FUN_01367fa0(self->unknowne8.get());
        return;
    }
    if (self->unknownf0 == 0)
        return;
    self->unknownf0 = 0;
    Object016b85e0 *node = self->node;
    if (!node)
        return;
    Source007b2d50 *source = static_cast<Source007b2d50 *>(node->component(D_57db090));
    if (!source)
        return;
    Float4A &rotation = self->unknown100;
    const float lengthSq = rotation.x * rotation.x + rotation.y * rotation.y +
                           rotation.z * rotation.z + rotation.w * rotation.w;
    const float length = sqrtf(lengthSq);
    const float inverse = 1.0f / sqrtf(lengthSq);
    const Vector4 scaled(rotation.x * inverse, rotation.y * inverse, rotation.z * inverse,
                         rotation.w * inverse);
    const Vector4 unit = selectBelow(length, VECTOR_EPSILON, VECTOR_W, scaled);
    rotation.set(lane(unit.v, 0), lane(unit.v, 1), lane(unit.v, 2), lane(unit.v, 3));
    const Float4A &position = self->unknown110;
    source->unknown170 = Float4(rotation.x, rotation.y, rotation.z, rotation.w);
    source->unknown160 = Float4(position.x, position.y, position.z, position.w);
}
