/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_object00774560.h"

/* derived name: FUN_011b0780 (func_011af640.cpp) with func_0128dc30.cpp's VECTOR_W */
void FUN_0128e690(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ); /* derived name */

/* derived name: the distance between two frames' positions */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    return sqrtf(lengthSquared(a.x - b.x, a.y - b.y, a.z - b.z));
}

/* derived names: slot 4 of the vtable at 0x16d79e8: frame `index` of the keys'
 * sets posed in the world: the length of each key's position kept at +0x80,
 * each key placed under the one before, the first under frame60; then the
 * first key's distance to the third at +0x130 and three of the frames at
 * +0xb0: the second the first key's position turned toward the third key's
 * around its own y axis (FUN_0128e690), the third and the fourth those
 * keys' own. */
void Object016d79e8::toWorld(int index)
{
    for (unsigned i = 0; i < count; ++i)
        values80.at(i) = length(sets28.at(i).frames.at(index).unknown0);
    place(frames40.at(0), frame60, sets28.at(0).frames.at(index));
    for (unsigned i = 1; i < count; ++i)
        place(frames40.at(i), frames40.at(i - 1), sets28.at(i).frames.at(index));
    reach130 = distance(frames40.at(2).unknown0, frames40.at(0).unknown0);
    framesb0[1].unknown0 = frames40.at(0).unknown0;
    const float x = frames40.at(0).unknown0.x;
    const float y = frames40.at(0).unknown0.y;
    const float z = frames40.at(0).unknown0.z;
    Float4A to;
    _mm_store_ps(&to.x, frames40.at(2).unknown0.vector());
    Float4A up;
    _mm_store_ps(&up.x, frames40.at(1).unknown0.vector());
    Vector4Loop aimed;
    const AxisValue01353470 axis = axisY(frames40.at(0).unknown10.xyzw);
    FUN_0128e690(&aimed, &to, &up, x, y, z, axis.x, axis.y, axis.z);
    _mm_store_ps(&framesb0[1].unknown10.xyzw.x, _mm_load_ps(aimed.v));
    framesb0[2] = frames40.at(2);
    framesb0[3] = frames40.at(3);
}
