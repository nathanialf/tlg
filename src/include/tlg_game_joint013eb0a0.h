/* src/include/tlg_game_joint013eb0a0.h: a joint placed against its node, and
 * the frame three classes of two units return for it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_JOINT013EB0A0_H
#define TLG_GAME_JOINT013EB0A0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"

/* derived names: a node whose position (+0x120) and rotation (+0x140) a
 * joint is placed against: the registered class Entity's worldPosition and
 * worldRotation, both four-float vectors (kind 7, the registration in
 * FUN_00c52960 at 0xc54e20), one class: FUN_013d95f0 copies each as two
 * 64-bit loads (0x13d9622..0x13d9631) */
struct Node013eb0a0 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc: held by the slots of FUN_013f74d0 */
    u8 unknown10[0x110];
    Float4A position; /* +0x120 */
    u8 unknown130[0x10];
    Quaternion rotation; /* +0x140 */
};

/* derived names: what a joint holds at +0x2a0, as far as FUN_00fb3150 reads
 * it (0xfb318a) */
struct Setting00fb3150 { /* derived name */
    u8 unknown0[0xc10];
    float unknownc10; /* +0xc10 */
};

struct Settings012444b0; /* func_01249ca0.cpp */

/* derived names: what a joint holds at +0x270, as far as FUN_00ff2bf0 reads
 * it: the two hands' weights (0xff2e21, 0xff2e27) */
struct Weights00ff2bf0 { /* derived name */
    u8 unknown0[0x8f0];
    float unknown8f0; /* +0x8f0: FUN_0125f2c0's two */
    u8 unknown8f4[0x1c];
    float unknown910; /* +0x910 */
    u8 unknown914[0x14];
    float unknown928; /* +0x928 */
    u8 unknown92c[0x1c];
    float unknown948; /* +0x948 */
};

struct Machine005888f0; /* tlg_game_machine005888f0.h */
class Object016b9108;

/* derived names: the skeleton's joints a rig places its limbs by, as far as FUN_00f37480 (0xf3780e
 * to 0xf3799e) and FUN_01201960 (0x1201cee to 0x1201e7e) read them: the first for the frames
 * that have none of their own */
struct RigJoints00f37480 { /* derived name */

    int joint0; /* +0x0 */
    u8 unknown4[0x24];
    int joint10; /* +0x28 */
    int joint11; /* +0x2c */
    int joint12; /* +0x30 */
    u8 unknown34[0xc];
    int joint16; /* +0x40 */
    int joint17; /* +0x44 */
    u8 unknown48[0x4];
    int joint19; /* +0x4c */
    int joint20; /* +0x50 */
};

/* derived names: a joint: its node at +0x40, its offset from the node's
 * position at +0x80 and its own rotation at +0x90 */
struct Joint013eb0a0 { /* derived name */
    u8 unknown0[0x40];
    Node013eb0a0 *node; /* +0x40 */
    u8 unknown48[0x18];
    Machine005888f0 *machine; /* +0x60: its lists of clips (0xf375a7) */
    u8 unknown68[0x18];
    Vec4 offset;         /* +0x80 */
    Quaternion rotation; /* +0x90 */
    u8 unknowna0[0x1a0];
    Object016b9108 *object240; /* +0x240: the model of FUN_00f37480 is its (0xf3769d) */
    Object016b9108 *object248; /* +0x248: and FUN_01201960's this one's (0x1201b7d) */
    u8 unknown250[0x20];
    const Weights00ff2bf0 *weights270; /* +0x270 */
    u8 unknown278[0x8];
    const Settings012444b0 *settings; /* +0x280 (FUN_012444b0) */
    u8 unknown288[0x18];
    Setting00fb3150 *unknown2a0; /* +0x2a0 */
    u8 unknown2a8[0x30];
    const RigJoints00f37480 *rigJoints; /* +0x2d8 */
};

/* derived names: the frame returned for a joint: a position and a
 * rotation. Built as the identity it is zero and the including unit's VECTOR_W, the
 * constant copied whole before the position is set (both 64-bit loads
 * before the zero's store, FUN_013eb210); built from two values it copies
 * each whole (16-byte moves). Its lanes are floats of a 16-byte aligned struct, so the
 * returned object's alignment is not known to the optimiser: the
 * rotation's lanes are read back with an unaligned load (`vmovups`). */
struct JointFrame013eb0a0 { /* derived name */

    /* the lanes left unset, as Float4A's own (slot 2 of Object016d7510,
     * FUN_01480e70, stores the position before it reads the node) */
    JointFrame013eb0a0() {}

    static JointFrame013eb0a0 identity() /* derived name */
    {
        JointFrame013eb0a0 frame;
        const Float4A unit(VECTOR_W);
        frame.position.set(0.0f, 0.0f, 0.0f, 0.0f);
        frame.rotation = unit;
        return frame;
    }

    JointFrame013eb0a0(const Float4A &position_, const Float4A &rotation_)
    {
        position = position_;
        rotation = rotation_;
    }

    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10 */
};

/* derived names: an object placed by a node at +0x10 (FUN_013eb210) */
struct Placed013eb210 { /* derived name */
    u8 unknown0[0x10];
    Node013eb0a0 *node; /* +0x10 */
};

/* derived name: the node's position and rotation, or zero and the including
 * unit's VECTOR_W without a node (copied whole as plain floats, then lane
 * by lane: two 64-bit loads, four 32-bit stores) */
inline JointFrame013eb0a0 nodeFrame(const Placed013eb210 *self) /* derived name */
{
    const Node013eb0a0 *node = self->node;
    if (node)
        return JointFrame013eb0a0(node->position, node->rotation.xyzw);
    return JointFrame013eb0a0::identity();
}

/* derived name: a frame set to a joint's: the node's position moved by the
 * offset (its w the offset's own), and the product of the joint's rotation
 * and the node's (FUN_013439c0) turned to w not negative */
inline void placeAgainst(JointFrame013eb0a0 &frame, const Joint013eb0a0 *joint) /* derived name */
{
    const Node013eb0a0 *node = joint->node;
    const float x = node->position.x + lane(joint->offset, 0);
    const float y = node->position.y + lane(joint->offset, 1);
    const float z = node->position.z + lane(joint->offset, 2);
    const float w = lane(joint->offset, 3);
    frame.position.x = x;
    frame.position.y = y;
    frame.position.z = z;
    frame.position.w = w;
    Quaternion product;
    FUN_013439c0(&product.xyzw, &joint->rotation.xyzw, &node->rotation.xyzw);
    frame.rotation = product.xyzw;
    makeWPositive(frame.rotation);
}

/* derived name: the same for a frame whose rotation is the class
 * FUN_0135b050 takes: the product is one too and copied whole, so the
 * rotation's address is one value from the copy to the calls (FUN_00fb33a0:
 * `lea r15, [rbp-0x80]` at 0xfb33c6, handed on at 0xfb35d3 and 0xfb3612) */
inline void placeAgainst(Frame016c1128 &frame, const Joint013eb0a0 *joint) /* derived name */
{
    const Node013eb0a0 *node = joint->node;
    const float x = node->position.x + lane(joint->offset, 0);
    const float y = node->position.y + lane(joint->offset, 1);
    const float z = node->position.z + lane(joint->offset, 2);
    const float w = lane(joint->offset, 3);
    frame.unknown0.x = x;
    frame.unknown0.y = y;
    frame.unknown0.z = z;
    frame.unknown0.w = w;
    Quaternion product;
    FUN_013439c0(&product.xyzw, &joint->rotation.xyzw, &node->rotation.xyzw);
    frame.unknown10 = product;
    makeWPositive(frame.unknown10.xyzw);
}

/* derived name: the joint's frame, made the identity first. The same body is
 * slot 2 of vtables in each of two units (FUN_013eb0a0, FUN_013eb510,
 * FUN_013eb6f0; FUN_01480ed0, FUN_01481320, FUN_01481470): `self` is not
 * read. */
inline JointFrame013eb0a0 jointFrame(const Joint013eb0a0 *joint) /* derived name */
{
    JointFrame013eb0a0 frame(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                             reinterpret_cast<const Float4A &>(VECTOR_W));
    placeAgainst(frame, joint);
    return frame;
}

/* derived name: a point taken out of a frame: turned in place by its
 * rotation, then moved by its position (0xff6156..0xff61b2) */
inline Float4 placed(const Float4A &position, const Float4A &rotation, const Float4 &source)
{
    Float4A point(source);
    FUN_0134b990(&rotation, &point);
    const float x = point.x + position.x;
    const float y = point.y + position.y;
    const float z = point.z + position.z;
    point.x = x;
    point.y = y;
    point.z = z;
    return Float4(point);
}

#endif
