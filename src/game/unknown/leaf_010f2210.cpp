/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_libc.h"

/* derived names: one cell of FUN_010f2210's grid: a height at +0x20 */
struct Cell010f2210 { /* derived name */
    u8 unknown0[0x20];
    float height; /* +0x20 */
    u8 unknown24[0xc];
};

/* derived names: the grid FUN_010ddf10 hands FUN_010f2210 (0x10df7ca,
 * 0x10df9cf, 0x10df9e7): two switches, its origin and rotation, and 21 by 11
 * cells 0.65 apart */
struct Grid010f2210 { /* derived name */
    u8 unknown0[0x4];
    int unknown4; /* +0x4 */
    u8 unknown8[0x4];
    int unknownc; /* +0xc */
    u8 unknown10[0x10];
    Float4A origin;             /* +0x20 */
    Quaternion rotation;        /* +0x30 */
    Cell010f2210 cells[21][11]; /* +0x40 */
};

/* derived names: FUN_010f2210: the grid's height under a position, -10000
 * when either switch is off: the position taken into the grid (less the
 * origin, turned by FUN_0135b050), its cells found along x (reversed) and z,
 * and the four heights blended */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */

// NONMATCHING: 106/131 at the base's 565 bytes (round 1830F, 6 compiles); every instruction the base's
// but one register pair: the second x cell lives in eax and the second z cell in ecx where the base has
// them the other way (0x10f229b `xor eax, eax` is z's second cell, ecx x's; from 0x10f22c5 on). Lead:
// the order the two axes' first-arm values are made in (both are hoisted to the top, 0x10f2299..0x10f22a4).
float FUN_010f2210(const Grid010f2210 *self, const Float4A &position) /* derived name */
{
    if (!self->unknownc || !self->unknown4)
        return -10000.0f;
    Float4A local(position);
    const float dx = local.x - self->origin.x;
    const float dy = local.y - self->origin.y;
    const float dz = local.z - self->origin.z;
    local.x = dx;
    local.y = dy;
    local.z = dz;
    FUN_0135b050(&self->rotation, &local);
    const float x = local.x;
    const float z = local.z;
    /* along x the cells run from +6.5 (the first) to -6.5 (the last), the
     * centre cell 10 at 0; along z from -3.25 to +3.25, the centre cell 5 */
    int x0, x1, z0, z1;
    float fx, fz;
    if (x > 6.5f) {
        fx = 0.0f;
        x0 = 0;
        x1 = 0;
    } else if (x < -6.5f) {
        fx = 1.0f;
        x0 = 20;
        x1 = 20;
    } else if (x < 0.0f) {
        const float t = -x / 0.65f;
        const int whole = (int)floorf(t);
        fx = t - (float)whole;
        x0 = 10 + whole;
        x1 = x0 + 1;
    } else {
        const float t = x / 0.65f;
        const int whole = (int)floorf(t);
        fx = 1.0f - (t - (float)whole);
        x1 = 10 - whole;
        x0 = x1 - 1;
    }
    if (z < -3.25f) {
        fz = 0.0f;
        z0 = 0;
        z1 = 0;
    } else if (z > 3.25f) {
        fz = 1.0f;
        z0 = 10;
        z1 = 10;
    } else if (z > 0.0f) {
        const float t = z / 0.65f;
        const int whole = (int)floorf(t);
        fz = t - (float)whole;
        z0 = 5 + whole;
        z1 = z0 + 1;
    } else {
        const float t = -z / 0.65f;
        const int whole = (int)floorf(t);
        fz = 1.0f - (t - (float)whole);
        z1 = 5 - whole;
        z0 = z1 - 1;
    }
    const float near = (1.0f - fz) * self->cells[x0][z0].height + fz * self->cells[x0][z1].height;
    const float far = (1.0f - fz) * self->cells[x1][z0].height + fz * self->cells[x1][z1].height;
    return near * (1.0f - fx) + far * fx;
}
