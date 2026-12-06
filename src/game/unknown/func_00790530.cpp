/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00790530 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1595594[16];
extern const char D_15955a4[13];
extern const char D_15955b1[8];
extern const char D_15955b9[10];

Name D_5818360(D_1595594, false);
Name D_5818340(D_15955a4, false);
Name D_5818344(D_15955b1, false);
Name D_5818480(D_15955b9, false);

/* derived names: a rotation as leaf_013435f0.cpp's types: four floats, and a
 * 4x4 matrix whose rows are the axes */
struct Quaternion { /* derived name */
    float x, y, z, w;
};

struct Matrix44 { /* derived name */
    Float4A rows[4];
};

/* the quaternion of a 4x4 matrix's rotation (leaf_013435f0.cpp) */
void FUN_013435f0(Quaternion *out, const Matrix44 *matrix); /* derived name */

/* derived names: the rotation whose axes are a direction (turned to the
 * side of a reference direction), the up axis, and the two crosses between:
 * the matrix's rows are the cross of the direction with the up axis, the
 * cross of the up axis with that, the up axis itself and this file's w axis */
// NONMATCHING: 21/81 single-unit, 309 bytes against 316 (round 1194C, 1 compile: the matrix now Float4A rows, 16-byte
// aligned as the base's frame shows; leaf_013435f0.cpp's Matrix44 the same): the base copies the up axis into the third
// row whole (vmovaps [rsi] to [rbp-0x40]) where this writes it lane by lane; the w axis and the result are moved as
// qwords and dwords in the base (the result two qword loads from -0x70/-0x68); the dot product's operands in the other order
void FUN_00790760(Float4 *out, float x, float y, float z, float referenceX, float referenceY,
                  float referenceZ, const Float4A &up) /* derived name */
{
    if (referenceX * x + referenceY * y + referenceZ * z < 0.0f) {
        x = -x;
        y = -y;
        z = -z;
    }
    const float sideX = up.z * y - up.y * z;
    const float sideY = up.x * z - up.z * x;
    const float sideZ = up.y * x - up.x * y;
    Matrix44
        matrix; /* 16-byte aligned in the base: rows at -0x60, the up axis copied in with vmovaps (0x790760) */
    matrix.rows[0].x = sideX;
    matrix.rows[0].y = sideY;
    matrix.rows[0].z = sideZ;
    matrix.rows[0].w = 0.0f;
    matrix.rows[1].x = up.y * sideZ - up.z * sideY;
    matrix.rows[1].y = up.z * sideX - up.x * sideZ;
    matrix.rows[1].z = up.x * sideY - up.y * sideX;
    matrix.rows[1].w = 0.0f;
    matrix.rows[2].x = up.x;
    matrix.rows[2].y = up.y;
    matrix.rows[2].z = up.z;
    matrix.rows[2].w = up.w;
    const Float4A &w = reinterpret_cast<const Float4A &>(VECTOR_W);
    matrix.rows[3].x = w.x;
    matrix.rows[3].y = w.y;
    matrix.rows[3].z = w.z;
    matrix.rows[3].w = w.w;
    Quaternion rotation;
    FUN_013435f0(&rotation, &matrix);
    *out = Float4(rotation.x, rotation.y, rotation.z, rotation.w);
}
