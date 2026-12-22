/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00774560.h"
#include "tlg_game_object00774760.h"
#include "tlg_game_quaternion.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a 4x4 matrix whose rows are the axes, as leaf_013435f0.cpp's */
struct Matrix44 { /* derived name */
    Float4A rows[4];
};

/* the quaternion of a 4x4 matrix's rotation (leaf_013435f0.cpp) */
void FUN_013435f0(Quaternion *out, const Matrix44 *matrix); /* derived name */

static const float EPSILON = 1e-5f; /* derived name */

/* FUN_0077bec0: slot 6 of the vtable at 0x16ad3b8 (Object016ad3b8,
 * tlg_game_object016ad3b8.h): after the body's reset, flags and the object
 * at +0x70 set, slot 22 asked: the argument's rotation relative to the one
 * that faces the body's direction at +0x5700, taken relative to the one at
 * +0xb0, is the one at +0xc0. The facing one is of a matrix whose rows are
 * the side axis (the up axis across the direction, its lanes read z before
 * x: 0x77c009, 0x77c00f; made unit length, zero where its square is no more
 * than the epsilon squared, 0x2edbe6fe),
 * the up axis, the direction as it is and the w axis. The base's body
 * (FUN_00774760) reads func_00775420.cpp's VECTOR_W (0x5817a20): it reaches
 * this one at the link, as FUN_00778370's */
void FUN_0077bec0(Object00774760 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown24.unknown0 = 1;
    self->unknown24.unknown4 = 1;
    self->unknown24.unknown8 = 1;
    self->unknown24.requested = 1;
    self->unknown24.unknown24 = 1;
    self->unknown70->unknownc8 = 0;
    self->unknown68->unknownc00->setUnknown60(0);
    self->unknown68->unknownc00->setUnknown64(self->unknown68->unknownb0c);
    if (!self->slot22())
        return;
    const Float4 direction(self->unknown68->unknown5700);
    const Float4A side(direction.z, 0.0f, -direction.x, 0.0f); /* the up axis across it */
    const float lengthSquared = side.x * side.x + side.y * side.y + side.z * side.z;
    const float scale =
        lengthSquared - EPSILON * EPSILON > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    Matrix44 matrix;
    matrix.rows[0] = Float4A(side.x * scale, side.y * scale, side.z * scale, 0.0f);
    matrix.rows[1] = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    matrix.rows[2] = Float4A(direction);
    matrix.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Quaternion facing;
    FUN_013435f0(&facing, &matrix);
    Float4A result, relative;
    const Float4A inverse(-facing.x, -facing.y, -facing.z, facing.w);
    FUN_013439c0(&relative, &inverse, &start->rotationd0);
    const Float4A &before = self->unknownb0;
    const Float4A beforeBack(-before.x, -before.y, -before.z, before.w);
    FUN_013439c0(&result, &relative, &beforeBack);
    self->unknownc0 = result;
}
