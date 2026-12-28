/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_float4a_sums.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aeab0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_0035a960 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];

Name D_57cf0c0(D_15ca420, false);

extern Type00503fb0 *D_5945fa0; /* derived name: OverlapSensorExt's type (regs) */

/* derived name: a rotation's angles (leaf_0134ab60.cpp) */
void FUN_0134ab60(Float4A *angles, const Float4A *rotation);     /* derived name */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* derived names: a volume with an OverlapSensorExt laid along an edge: put
 * half way between the edge's two nodes, turned from the z axis to the way
 * from the first to the second with no roll, and its box made as long as the
 * edge: `halfSize`'s x and y, and half the distance for its z. This file's
 * (it reads the file's own copy of VECTOR_Z, 0x57cf040 at 0x35ac60).
 * Called by FUN_00352860 and FUN_00357870. */
void FUN_0035aae0(Object016b85e0 *volume, const Object016aeab0 *edge, const Float4 &halfSize)
{
    OverlapSensorExt *sensor = static_cast<OverlapSensorExt *>(volume->component(D_5945fa0));
    if (!sensor)
        return;
    const Float4A from(edge->first()->unknown120);
    const Float4A &to = edge->second()->unknown120;
    const float x = to.x - from.x;
    const float y = to.y - from.y;
    const float z = to.z - from.z;
    const float lengthSquared = x * x + y * y + z * z;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4A direction(scale * x, scale * y, scale * z, 0.0f);
    const Float4A middle((from + to) * 0.5f);
    FUN_00c57c10(volume, &middle);
    const Object0020d4b0 turn(VECTOR_Z.floats(), direction);
    Float4A angles;
    FUN_0134ab60(&angles, &turn.rotation.xyzw);
    angles.z = 0.0f;
    Float4A rotation;
    FUN_0020c3b0(&rotation, angles.x, angles.y, angles.z);
    FUN_00c57f00(volume, &rotation);
    if (PhysicsShapeBox *box = static_cast<PhysicsShapeBox *>(sensor->PhysicsShape.get())) {
        Float4A size(halfSize);
        size.z = sqrtf(lengthSquared) * 0.5f;
        box->setHalfSize(size);
    }
}
