/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0056bc30 (2/51, 160 bytes for 260): this unit's stage 1 folds VECTOR_Y to (0, 1, 0): its initializer holds only the header's nineteen constants, so GlobalOpt's constructor evaluator runs it whole and commits the invariant copies as constants; the base reads 0x57dbf90 lane by lane because its unit's initializer (0x5513a0, 108682 bytes, Names and registrations) cannot be evaluated. The function belongs in that unit and waits for it (its VECTOR_Y placement comes with the full unit, no config row for a draft). The normal's lanes are copied as integers in the base (`mov r8d; vmovd`), not yet compared. */
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: the four planes of a volume's sides and the four planes
 * through its edges, made for FUN_0054de60, FUN_0056bd40 and FUN_0057b0f0
 * (the planes at +0xb0 of FUN_0056bd40's object, the corners its first five
 * vectors, the normals the four from +0x50): plane i is normal i through
 * corner i, and edge plane i holds this unit's VECTOR_Y (0x57dbf90, read
 * lane by lane) and the edge from corner i to corner i + 1. */
void FUN_0056bc30(Float4 *planes, Float4 *edges, const Float4 *corners,
                  const Float4 *normals) /* derived name */
{
    const Vector4 &up = VECTOR_Y;
    for (int i = 0; i < 4; ++i) {
        const Float4 &normal = normals[i];
        planes[i] =
            Float4(normal.x, normal.y, normal.z,
                   normal.x * corners[i].x + normal.y * corners[i].y + normal.z * corners[i].z);
        const Float4 &from = corners[i];
        const Float4 &to = corners[i + 1];
        const float dx = to.x - from.x;
        const float dy = to.y - from.y;
        const float dz = to.z - from.z;
        const float x = lane(up.v, 1) * dz - lane(up.v, 2) * dy;
        const float y = lane(up.v, 2) * dx - lane(up.v, 0) * dz;
        const float z = lane(up.v, 0) * dy - lane(up.v, 1) * dx;
        edges[i] = Float4(x, y, z, x * from.x + y * from.y + z * from.z);
    }
}
