/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_unitdirection.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* the quaternion of a 4x4 matrix's rotation (leaf_013435f0.cpp) */
void FUN_013435f0(Quaternion *out, const Matrix01343890 *matrix); /* derived name */

/* derived name: into out[0..3], the rotation of a path at a distance along the
 * point at index: its rows are the point's normal, the cross of the direction
 * with it and the direction. Within reach of either end both turn towards the
 * neighbour's there, by the rule FUN_007a5d90 turns the direction by, whose
 * parameters these are (0x791107, 0x791c0e, 0x79227b, 0x7927d6). rax is not set
 * at the return (0x7a66cb), as FUN_007a5d90's is not. */
// NONMATCHING: 1,171 bytes for 1,200, 17 of 272 instructions equal (round 2880S): registers from 0x7a6241 on
// (the base keeps the stack guard's address in r14 and `out` in rbx) and the order of the arithmetic from
// 0x7a6337 on.
void FUN_007a6230(float *out, const PathPoint00b0bbf0 *path, int index, int forward, unsigned mask,
                  float reach, float distance)
{
    const PathPoint00b0bbf0 &point = path[index];
    Float4A direction = point.direction;
    Float4A normal = point.normal;
    const float half = point.length * 0.5f;
    const float range = reach < half ? reach : half;
    const float left = point.length - distance;
    if (range > distance || left < range) {
        const int side = range > distance ? forward : !forward;
        int neighbour = -1;
        if (side) {
            if (point.hasNext)
                neighbour = point.next;
        } else {
            if (point.hasPrevious)
                neighbour = point.previous;
        }
        if (neighbour != -1 && (!mask || (path[neighbour].flags & mask))) {
            const float near = range > distance ? distance : left;
            const float share = 1.0f - near / range;
            const float weight = share < 0.0f ? 0.0f : (share < 1.0f ? share : 1.0f);
            const Float4A otherDirection = path[neighbour].direction;
            const Float4A otherNormal = path[neighbour].normal;
            const Float4A turned = unitDirection(
                Float4A(direction.x + otherDirection.x, direction.y + otherDirection.y,
                        direction.z + otherDirection.z, direction.w));
            const Float4A leaned =
                unitDirection(Float4A(normal.x + otherNormal.x, normal.y + otherNormal.y,
                                      normal.z + otherNormal.z, normal.w));
            direction = unitDirection(Float4A(direction.x + (turned.x - direction.x) * weight,
                                              direction.y + (turned.y - direction.y) * weight,
                                              direction.z + (turned.z - direction.z) * weight,
                                              direction.w));
            normal = unitDirection(Float4A(normal.x + (leaned.x - normal.x) * weight,
                                           normal.y + (leaned.y - normal.y) * weight,
                                           normal.z + (leaned.z - normal.z) * weight, normal.w));
        }
    }
    const Float4A across =
        unitDirection(Float4A(direction.y * normal.z - direction.z * normal.y,
                              direction.z * normal.x - direction.x * normal.z,
                              direction.x * normal.y - direction.y * normal.x, 0.0f));
    Matrix01343890 frame;
    frame.rows[0] = normal;
    frame.rows[1] = across;
    frame.rows[2] = direction;
    frame.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Quaternion rotation;
    FUN_013435f0(&rotation, &frame);
    const Float4 result = rotation.xyzw.unaligned();
    out[0] = result.x;
    out[1] = result.y;
    out[2] = result.z;
    out[3] = result.w;
}
