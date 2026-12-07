/* Game-region types of FUN_0145a690 and its copy FUN_0145a840 (all names
 * derived). */
#ifndef TLG_GAME_POSE0145A690_H
#define TLG_GAME_POSE0145A690_H

#include <xmmintrin.h>

#include "tlg_types.h"

/* derived names throughout: four floats, 16-byte aligned, cleared when made.
 * The class has its own copy constructor, so a value of it is returned and
 * passed in memory (the negated rotation is one aligned store to the frame,
 * the limit's four lanes are read before the choice); its assignment is the
 * compiler's (one aligned move each way). It is read as a vector for its
 * negation and for a lane. */
struct alignas(16) Vector0145a690 {
    float x;
    float y;
    float z;
    float w;

    Vector0145a690() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

    Vector0145a690(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    Vector0145a690(const Vector0145a690 &other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

    __m128 vector() const
    {
        return _mm_loadu_ps(&x);
    }

    float lastLane() const
    {
        return vector()[3];
    }

    Vector0145a690 operator-() const
    {
        Vector0145a690 result;
        _mm_store_ps(&result.x, _mm_xor_ps(vector(), _mm_set1_ps(-0.0f)));
        return result;
    }
};

/* The limits the last lane is held against, lane by lane (0x5ad6040, zeros
 * until a start-up function writes them; not traced). */
extern Vector0145a690 D_5ad6040;

/* Each lane of `below` where the scalars' lane is below the limit's, else of
 * `other`. Both sides of the comparison are this function's own copies (the
 * scalar stays on the left of each comparison, the limit's four lanes are
 * read before the choice). */
inline Vector0145a690 chooseBelow(Vector0145a690 scalars, Vector0145a690 limit,
                                  const Vector0145a690 &below, const Vector0145a690 &other)
{
    return Vector0145a690(
        scalars.x < limit.x ? below.x : other.x, scalars.y < limit.y ? below.y : other.y,
        scalars.z < limit.z ? below.z : other.z, scalars.w < limit.w ? below.w : other.w);
}

/* The rotation with its lanes negated where its last lane is below the
 * limit's. The negation is made here, after the limit is read, and is this
 * function's temporary: it sits above the caller's position in the frame. */
inline Vector0145a690 aboveLimit(const Vector0145a690 &rotation, const Vector0145a690 &limit)
{
    float last = rotation.lastLane();
    return chooseBelow(Vector0145a690(last, last, last, last), limit, -rotation, rotation);
}

/* Each file holds its own limits: this one's, FUN_013fccf0's copies read
 * theirs */
inline Vector0145a690 aboveLimit(const Vector0145a690 &rotation)
{
    return aboveLimit(rotation, D_5ad6040);
}

struct Joint0145a690 {
    Vector0145a690 position; /* +0x0 */
    Vector0145a690 rotation; /* +0x10 */
    Vector0145a690 vector;   /* +0x20: copied into a vector set (FUN_013fcfd0) */
    u8 unknown30[0x10];
};

/* derived names: a pose of a rig's layer, its joints from +0x10 (their
 * count not traced) */
struct LayerPose0145a690 { /* derived name */
    u8 unknown0[0x10];
    Joint0145a690 joints[1]; /* +0x10 */
};

/* derived names: a layer of a rig, 0xa8 bytes (the fifth at +0x2a0) */
struct RigLayer0145a690 {    /* derived name */
    LayerPose0145a690 *pose; /* +0x0 */
    u8 unknown8[0xa0];
};

struct Rig0145a690 {
    u8 unknown0[0xf0];
    Joint0145a690 *joints;    /* +0xf0 */
    RigLayer0145a690 *layers; /* +0xf8 */
    u32 layerCount;           /* +0x100 */

    /* the joints of a layer's pose, none past the last layer (FUN_013fd770
     * reads the fifth's: `cmp dword [rig+0x100], 5; jb`) */
    Joint0145a690 *layerJoints(u32 index) const /* derived name */
    {
        return index < layerCount ? layers[index].pose->joints : 0;
    }
};

struct Owner0145a690 {
    u8 unknown0[0x68];
    Rig0145a690 *rig; /* +0x68 */
    u8 unknown70[0xd0];
    Joint0145a690 *joints; /* +0x140 */

    Joint0145a690 *joint(int index) const
    {
        return joints + index;
    }
};

struct Node0145a690 {
    Vector0145a690 position;      /* +0x0 */
    Vector0145a690 rotation;      /* +0x10 */
    Vector0145a690 startPosition; /* +0x20 */
    Vector0145a690 startRotation; /* +0x30 */
};

struct Link0145a690 {
    Node0145a690 *node; /* +0x0 */
    u8 unknown8[0x10];
};

struct Object0145a690 {
    u8 unknown0[0x8];
    Owner0145a690 *owner; /* +0x8 */
    int *joints;          /* +0x10: the owner's joint of each link */
    u8 unknown18[0x10];
    Link0145a690 *links; /* +0x28 */
    u8 unknown30[0x68];
    u32 count; /* +0x98 */

    Node0145a690 *node(int index) const
    {
        return links[index].node;
    }

    int joint(int index) const
    {
        return joints[index];
    }
};

/* Each link's node takes its joint's position and rotation from the owner's
 * pose, the rotation negated where its w is below the file's limit; then
 * each node's start is its current pair (FUN_013fccf0 and its copies). */
template <typename Object> inline void poseNodes0145a690(Object *self, const Vector0145a690 &limit)
{
    for (u32 i = 0; i < self->count; i++) {
        Node0145a690 *node = self->node(i);
        int joint = self->joint(i);
        Owner0145a690 *from = self->owner;
        node->position = from->joint(joint)->position;
        node->rotation = from->joint(joint)->rotation;
        node->rotation = aboveLimit(node->rotation, limit);
    }
    for (u32 i = 0; i < self->count; i++) {
        Node0145a690 *node = self->node(i);
        node->startPosition = node->position;
        node->startRotation = node->rotation;
    }
}

/* The fifth joint's position in the owner's pose is the rig's rotation slot
 * of that joint with a w of 1; then the nodes are posed (poseNodes0145a690
 * with this file's limit). */
template <typename Object> inline void resetNodes0145a690(Object *self)
{
    Vector0145a690 position;
    Owner0145a690 *owner = self->owner;
    int root = self->joint(4);
    position = owner->rig->joints[root].rotation;
    Joint0145a690 &target = owner->joints[root];
    target.position = position;
    target.position.w = 1.0f;
    poseNodes0145a690(self, D_5ad6040);
}

#endif
