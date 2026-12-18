/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_simd.h"

/* derived name: func_0108cf60.cpp's rotation builder (FUN_011b0780's body with that
 * file's VECTOR_W): from a position toward a target, up toward a second
 * point, about the axis given */
void FUN_0108d120(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ);

/* derived name: the rotation of a joint at a frame aimed at a target frame's
 * position and bent toward a third frame's, about the y axis of the frame's
 * rotation; `side` -1 for a joint that bends the other way: the axis
 * reversed and the result turned half about its x axis (the product with
 * (1, 0, 0, 0) written out: w, z, -y, -x), lane by lane from a copy in the
 * builder's own slot (0x13fd40a..0x13fd445). The position read and the two
 * others copied out whole before the axis is taken (0x13fd2a9..0x13fd2e2);
 * the rotation is returned in the builder's slot, a temporary of its own for
 * each call (-0x70, -0x80) */
static inline Vector4Loop aim(const Frame016c1128 &from, const Frame016c1128 &target,
                              const Frame016c1128 &bend, float side) /* derived name */
{
    const float x = from.unknown0.x;
    const float y = from.unknown0.y;
    const float z = from.unknown0.z;
    Float4A to;
    _mm_store_ps(&to.x, _mm_load_ps(&target.unknown0.x));
    Float4A toward;
    _mm_store_ps(&toward.x, _mm_load_ps(&bend.unknown0.x));
    const AxisValue01353470 axis = axisY(from.unknown10.xyzw);
    Vector4Loop result;
    FUN_0108d120(&result, &to, &toward, x, y, z, side * axis.x, side * axis.y, side * axis.z);
    if (side < 0.0f) {
        const Vector4Loop q(result);
        result.set(q[3], q[2], -q[1], -q[0]);
    }
    return result;
}

/* derived name: the distance between two positions */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    return sqrtf(lengthSquared(a.x - b.x, a.y - b.y, a.z - b.z));
}

/* derived names: the current record's limb from the object's frames: the
 * first joint at the first frame aimed at the third and bent toward the
 * second, the second joint at the third frame aimed at the fifth and bent
 * the other way toward the fourth, the third joint the fifth frame, then the
 * two lengths between them. Called by FUN_0107b510 at 0x107c0aa and 0x107c25b. */
void Object016d5710::FUN_013fd250()
{
    recordsc8.at(unknowne8).joints[0].position = frames40.at(0).unknown0;
    _mm_store_ps(&recordsc8.at(unknowne8).joints[0].rotation.x,
                 _mm_load_ps(aim(frames40.at(0), frames40.at(2), frames40.at(1), 1.0f).v));
    recordsc8.at(unknowne8).joints[1].position = frames40.at(2).unknown0;
    _mm_store_ps(&recordsc8.at(unknowne8).joints[1].rotation.x,
                 _mm_load_ps(aim(frames40.at(2), frames40.at(4), frames40.at(3), -1.0f).v));
    Pair013fb000 &last = recordsc8.at(unknowne8).joints[2];
    const Frame016c1128 &frame = frames40.at(4);
    last.position = frame.unknown0;
    last.rotation = frame.unknown10.xyzw;
    Record013fb000 &record = recordsc8.at(unknowne8);
    record.lengths[0] = distance(record.joints[1].position, record.joints[0].position);
    record.lengths[1] = distance(record.joints[2].position, record.joints[1].position);
}
