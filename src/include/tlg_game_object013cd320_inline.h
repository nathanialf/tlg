/* src/include/tlg_game_object013cd320_inline.h: the two inline members of Object013cd320 (tlg_game_object00c1b7f0.h) that make a pose's
 * position and rotation again. Inline in the base: 0x13ce2d0 and 0x13ce660 stand in the stretch that holds each file's
 * inline functions, in the order of the files (40 files, no exception), in func_00f509e0.cpp's range, the first file
 * that keeps them; they read that file's VECTOR_W. A caller's file sees that neither keeps the address it is given:
 * FUN_01430ae0 holds its parent's position in registers over a turn (0x1430bad). */
#ifndef TLG_GAME_OBJECT013CD320_INLINE_H
#define TLG_GAME_OBJECT013CD320_INLINE_H

#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationproduct.h"
#include "tlg_game_rows0134b9f0.h"
#include "tlg_game_vector.h"

/* derived name: the rotation of a skeleton's pose with its parents' applied,
 * made when the pose's flag says so and kept: the parent's rotation (made
 * the same way) times the pose's own, or for a root the skeleton's rotation
 * times its data's, turned to w not negative; the product turned the same
 * way, kept, and handed out */
// The pose's own rotation is stored whole into its four floats; the identity copies are the unit's
// VECTOR_W assigned as the Float4A it is read as (Float4A's own assignment: one aligned move each way,
// each copy its own load, 0x13ce6c0, 0x13ce6e6, 0x13ce714), the result's copy after the parent is read.
inline void Object013cd320::FUN_013ce660(Quaternion *rotation, int index,
                                         const Entry00c14000 *given) /* derived name */
{
    Slot013cd320 &slot = world.poses[index];
    if (!(*slot.state & 2)) {
        rotation->xyzw = slot.rotation;
        return;
    }
    Quaternion local;
    _mm_store_ps(&local.xyzw.x, given[index].transform.rotation.xyzw.vector());
    const int parent = bone(index)->parentIndex;
    Quaternion result;
    result.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
    if (parent >= 0) {
        Quaternion parentRotation;
        parentRotation.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        FUN_013ce660(&parentRotation, parent, given);
        FUN_013439c0(&result.xyzw, &parentRotation.xyzw, &local.xyzw);
    } else {
        Quaternion root;
        root.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        FUN_013439c0(&root.xyzw, &rootFrame.unknown10.xyzw, &model->unknown140.xyzw);
        makeWPositive(root.xyzw);
        FUN_013439c0(&result.xyzw, &root.xyzw, &local.xyzw);
    }
    makeWPositive(result.xyzw);
    slot.rotation = result.xyzw;
    *slot.state &= ~2;
    rotation->xyzw = slot.rotation;
}

/* derived name: the position of a skeleton's pose with its parents' applied,
 * made when the pose's flag says so and kept: the pose's own position turned
 * by the parent's rotation and added to the parent's position (each made the
 * same way), or for a root turned by the skeleton's rotation times its
 * data's and added to the sum of their positions; w is the first row's */
// NONMATCHING: 925 bytes for 900 single-unit, 87 of 186 (round 1806F: the identity copies are VECTOR_W
// assigned whole, as in FUN_013ce660; 975 bytes in round 1804F): the flow, the callees and their order, the
// fields, the bit, the copies and the sums' order in x and y are the base's. Left: the base reads the first
// row's z and w as ONE 64-bit load in each arm (`mov rax, [rbp-0x68]`, z by `vmovd xmm4, eax` at 0x13ce425
// and 0x13ce5ba, w by `shr rax, 0x20` and an integer store at 0x13ce617): GVN's widening of an earlier
// INTEGER load of z (MemoryDependenceAnalysis getLoadLoadClobberFullWidthSize returns 0 for a float load;
// the rows' 16-byte alignment, 0x134bb12, is the other half of its test); here z is a float load and the z
// sums take another order through Reassociate (base 0x13ce5d2: (x*z0 + y*z1) + (z*z2 + origin z)). Lead:
// the source form that reads z as an integer (a lane copy of the row) in each arm, not found. Round 1808F
// (1 compile, taken back): `world.position = rows.rows[0];` after FUN_0134b9f0 in each arm (the lanes then
// overwritten) gives four separate dword loads, each kept by the store to world between them (rows escapes
// to FUN_0134b9f0, so a store through world may alias it): 50/203. So in the base nothing is stored between
// z's integer load and w's, and x and y are float loads (memory operands, 0x13ce40c): only z's first read is
// integer, which GVN forwards to the z products and widens with w's (the copy's x and y loads would have been
// forwarded from earlier float reads of x and y, z having none before the copy).
inline void Object013cd320::FUN_013ce2d0(Float4A *position, int index,
                                         const Entry00c14000 *given) /* derived name */
{
    Slot013cd320 &slot = world.poses[index];
    if (!(*slot.state & 1)) {
        *position = slot.position;
        return;
    }
    const Float4A &own = given[index].transform.position;
    const float x = own.x;
    const float y = own.y;
    const float z = own.z;
    const int parent = bone(index)->parentIndex;
    Rows0134b9f0 rows;
    float worldX;
    float worldY;
    float worldZ;
    if (parent >= 0) {
        Quaternion parentRotation;
        parentRotation.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        Float4A parentPosition(0.0f, 0.0f, 0.0f, 0.0f);
        FUN_013ce660(&parentRotation, parent, given);
        FUN_013ce2d0(&parentPosition, parent, given);
        FUN_0134b9f0(&rows, parentRotation.xyzw);
        worldX = rows.rows[0].x * x + rows.rows[1].x * y + rows.rows[2].x * z + parentPosition.x;
        worldY = rows.rows[0].y * x + rows.rows[1].y * y + rows.rows[2].y * z + parentPosition.y;
        worldZ = rows.rows[0].z * x + rows.rows[1].z * y + rows.rows[2].z * z + parentPosition.z;
    } else {
        Quaternion root;
        root.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        FUN_013439c0(&root.xyzw, &rootFrame.unknown10.xyzw, &model->unknown140.xyzw);
        makeWPositive(root.xyzw);
        const float originX = rootFrame.unknown0.x + model->unknown120.x;
        const float originY = rootFrame.unknown0.y + model->unknown120.y;
        const float originZ = rootFrame.unknown0.z + model->unknown120.z;
        FUN_0134b9f0(&rows, root.xyzw);
        worldX = rows.rows[0].x * x + rows.rows[1].x * y + rows.rows[2].x * z + originX;
        worldY = rows.rows[0].y * x + rows.rows[1].y * y + rows.rows[2].y * z + originY;
        worldZ = rows.rows[0].z * x + rows.rows[1].z * y + rows.rows[2].z * z + originZ;
    }
    slot.position.set(worldX, worldY, worldZ, rows.rows[0].w);
    *slot.state &= ~1;
    *position = slot.position;
}

#endif
