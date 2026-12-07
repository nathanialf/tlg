/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a joint as FUN_005a8050 reads it: its parent's index at
 * +0x27a, negative for a root */
struct Joint005a8050 { /* derived name */
    u8 unknown0[0x27a];
    s16 parent; /* +0x27a */
};

/* derived names: the skeleton: its joints by index from +0x0 */
struct Skeleton005a8050 {   /* derived name */
    Joint005a8050 **joints; /* +0x0 */
};

/* derived names: one joint's pose, 0x40 bytes: a point, a rotation, and
 * 0x20 bytes this function does not read (not traced) */
struct Pose005a8050 { /* derived name */
    Float4 position;  /* +0x0 */
    Float4A rotation; /* +0x10 */
    u8 unknown20[0x20];
};

/* derived names: sixteen floats returned by value, four rows
 * (func_010ef520.cpp) */
struct Rows0134b9f0 { /* derived name */
    Float4Data rows[4];
};

/* derived names: the product of two rotations (tlg_game_object00774560.h)
 * and a rotation as four rows (func_010ef520.cpp); neither written */
void FUN_013439c0(Float4A *product, const Float4A *first, const Float4A *second); /* derived name */
void FUN_0134b9f0(Rows0134b9f0 *rows, const Float4Data &q); /* derived name: func_00315310.cpp */

/* derived names: a joint's pose made whole from its parent's (called by
 * FUN_0054de60 and FUN_00aec5d0): the parent first when it is not done
 * yet, then the joint's rotation turned by the parent's and its point
 * carried through the parent's rotation and moved by the parent's point
 * (w 1); the joint is marked done either way. */
// NONMATCHING: 63/89, 379 bytes for 380 (seven compiles; landed: the translation's three sums
// before its stores, the point built whole then assigned; FUN_013439c0 declared void as its body
// is, 61 to 63). Left: (a) the base takes the
// parent's rotation address (`lea r15`) before the index's `shl r13`; (b) the translation's
// adds fold the matrix row (the parent's point loaded first) where this build folds the point;
// (c) the x and y lanes reassociated as y*m1 + ((x*m0 + z*m2) + t) in the base (MachineCombiner;
// the z lane is t + ((x*m0 + y*m1) + z*m2) in both).
void FUN_005a8050(Pose005a8050 *poses, const Skeleton005a8050 *skeleton, int index, int *done)
{
    const int parent = skeleton->joints[index]->parent;
    if (parent >= 0) {
        if (done[parent] == 0)
            FUN_005a8050(poses, skeleton, parent, done);
        Pose005a8050 &from = poses[parent];
        Pose005a8050 &pose = poses[index];
        Float4A product;
        FUN_013439c0(&product, &from.rotation, &pose.rotation);
        pose.rotation = product;
        Rows0134b9f0 m;
        FUN_0134b9f0(&m, reinterpret_cast<const Float4Data &>(from.rotation));
        const float tx = from.position.x + m.rows[3].x;
        const float ty = from.position.y + m.rows[3].y;
        const float tz = from.position.z + m.rows[3].z;
        m.rows[3].x = tx;
        m.rows[3].y = ty;
        m.rows[3].z = tz;
        const float x = pose.position.x;
        const float y = pose.position.y;
        const float z = pose.position.z;
        pose.position = Float4(tx + (x * m.rows[0].x + y * m.rows[1].x + z * m.rows[2].x),
                               ty + (x * m.rows[0].y + y * m.rows[1].y + z * m.rows[2].y),
                               tz + (x * m.rows[0].z + y * m.rows[1].z + z * m.rows[2].z), 1.0f);
    }
    done[index] = 1;
}
