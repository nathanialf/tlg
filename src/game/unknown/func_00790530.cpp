/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"
#include "tlg_game_quaternion.h"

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

/* the quaternion of a 4x4 matrix's rotation (leaf_013435f0.cpp) */
void FUN_013435f0(Quaternion *out, const Matrix01343890 *matrix); /* derived name */

/* derived names: the rotation whose axes are a direction (turned to the
 * side of a reference direction), the up axis, and the two crosses between:
 * the matrix's rows are the cross of the direction with the up axis, the
 * cross of the up axis with that, the up axis itself and this file's w axis.
 * Both crosses are made whole before the matrix is filled, each product
 * with the second vector's lane first (the six of the second row at
 * 0x7907f7 to 0x79080b, ahead of the first row's stores at 0x79080f); the
 * up axis is copied into the third row whole (vmovaps at 0x790843 and
 * 0x79084b); the w axis is this file's VECTOR_W (two qword loads at
 * 0x7907bc and 0x7907c3, four dword stores at 0x790850 to 0x790861); the
 * result is copied lane after lane (z and w are read at 0x790876, behind
 * the stores of x and y) */
// NONMATCHING: 78/81 in the mini, 316 bytes as the base's (rounds 2500S and 2502S): the test's three products
// have the direction's lane first in the base (0x790772, 0x790776, 0x790781: `vmulss xmm3, xmm0, xmm3`) and the
// reference's first here, whichever way the text has them
void FUN_00790760(Float4 *out, float x, float y, float z, float referenceX, float referenceY,
                  float referenceZ, const Float4A &up) /* derived name */
{
    if (x * referenceX + y * referenceY + z * referenceZ < 0.0f) {
        x = -x;
        y = -y;
        z = -z;
    }
    const Float4A side(up.z * y - up.y * z, up.x * z - up.z * x, up.y * x - up.x * y, 0.0f);
    const Float4A top(side.z * up.y - side.y * up.z, side.x * up.z - side.z * up.x,
                      side.y * up.x - side.x * up.y, 0.0f);
    Matrix01343890 matrix;
    matrix.rows[0] = side;
    matrix.rows[1] = top;
    matrix.rows[2] = up;
    matrix.rows[3] = Float4A(VECTOR_W);
    Quaternion rotation;
    FUN_013435f0(&rotation, &matrix);
    out->x = rotation.xyzw.x;
    out->y = rotation.xyzw.y;
    out->z = rotation.xyzw.z;
    out->w = rotation.xyzw.w;
}
