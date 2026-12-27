/* src/include/tlg_game_object013cd320_inline.h: the two inline members of Object013cd320 (tlg_game_object00c1b7f0.h) that make a pose's
 * position and rotation again. Inline in the base: 0x13ce2d0 and 0x13ce660 stand in the stretch that holds each file's
 * inline functions, in the order of the files (40 files, no exception), in func_00f509e0.cpp's range, the first file
 * that keeps them; they read that file's VECTOR_W. A caller's file sees that neither keeps the address it is given:
 * FUN_01430ae0 holds its parent's position in registers over a turn (0x1430bad). */
#ifndef TLG_GAME_OBJECT013CD320_INLINE_H
#define TLG_GAME_OBJECT013CD320_INLINE_H

#include "tlg_game_float4a_sums.h"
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
// NONMATCHING: 920 bytes for 900, 183 instructions for 186, 56 equal with their registers (round 2754B, in a mini). The
// place is made by the vector's operators (tlg_game_float4a_sums.h): the base's products stand row by row (the second
// row by y at 0x13ce3f5, the first by x at 0x13ce40c, the third by z at 0x13ce416; again from 0x13ce58a), w is the
// first row's and the root's place is the skeleton's own plus the data's (0x13ce52f to 0x13ce551). Left: the base reads
// the first row's z and w as one 64-bit load in each arm (0x13ce3ea, 0x13ce586; z by `vmovd` at 0x13ce425 and 0x13ce5ba,
// w by `shr rax, 0x20` at 0x13ce601), here z is a float of its own and w a 32-bit load; and x, y and z of the pose's own
// place stand in other registers at 0x13ce337. FUN_013ef880 and its copies show the same paired load of a frame's lanes
// copied and then summed (0x13efa1e; place(), tlg_game_placeframe.h).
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
    Float4A turned;
    if (parent >= 0) {
        Quaternion parentRotation;
        parentRotation.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        Float4A parentPosition(0.0f, 0.0f, 0.0f, 0.0f);
        FUN_013ce660(&parentRotation, parent, given);
        FUN_013ce2d0(&parentPosition, parent, given);
        FUN_0134b9f0(&rows, parentRotation.xyzw);
        turned = rows.rows[0] * x + rows.rows[1] * y + rows.rows[2] * z + parentPosition;
    } else {
        Quaternion root;
        root.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        FUN_013439c0(&root.xyzw, &rootFrame.unknown10.xyzw, &model->unknown140.xyzw);
        makeWPositive(root.xyzw);
        const Float4A origin = rootFrame.unknown0 + model->unknown120;
        FUN_0134b9f0(&rows, root.xyzw);
        turned = rows.rows[0] * x + rows.rows[1] * y + rows.rows[2] * z + origin;
    }
    slot.position = turned;
    *slot.state &= ~1;
    *position = slot.position;
}

#endif
