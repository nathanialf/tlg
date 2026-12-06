/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_00315310 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 11 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15646bf[30];
extern const char D_1565a3d[7];
extern const char D_1570b4e[10];
extern const char D_15a5ce3[12];
extern const char D_15be169[5];
extern const char D_15c6d3c[6];
extern const char D_15c6d42[16];
extern const char D_15c83d7[6];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cd220(D_15ca420, false);
Name D_57cd224(D_15cb5dd, false);
Name D_57cd228(D_15cb5e6, false);
Name D_57cc6d0(D_15be169, false);
Name D_57cc6d4(D_1565a3d, false);
Name D_57cc6d8(D_15c83d7, false);
Name D_57cd0c8(D_1570b4e, false);
Name D_57cd0cc(D_15a5ce3, false);
Name D_57cd0f0(D_15c6d3c, false);
Name D_57cd0f4(D_15c6d42, false);
Name D_57cd0d0(D_15646bf, false);

/* derived names: a rotation as a quaternion, x, y, z and w (leaf_00616e70.cpp
 * also gives it 16-byte alignment; read here lane by lane only) */
struct Quaternion { /* derived name */
    float x, y, z, w;
};

/* derived name: FUN_0134b910, the z axis the rotation turns this file's
 * VECTOR_Z into: twice the rotation's terms added to VECTOR_Z's x, y and z
 * lane by lane, its w copied; out pointer first, nothing returned */
// NONMATCHING: 123 bytes, size and operations equal, the products in the
// base's order (round 1014S, three compiles: the results kept in locals
// until the stores, as the base loads everything first); left the load
// order (base x, z, w, y; here w, x, z, y) and with it every register and
// each product's operand order (base w*x in xmm4*xmm0)
void FUN_0134b910(Float4 *out, const Quaternion *q) /* derived name */
{
    const Float4Data &axis = reinterpret_cast<const Float4Data &>(VECTOR_Z);
    const float wx = q->w * q->x;
    const float zx = q->z * q->x;
    const float xx = q->x * q->x;
    const float yy = q->y * q->y;
    const float wy = q->w * q->y;
    const float zy = q->z * q->y;
    const float x = 2.0f * (wy + zx) + axis.x;
    const float y = 2.0f * (zy - wx) + axis.y;
    const float z = 2.0f * (-xx - yy) + axis.z;
    const float w = axis.w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
