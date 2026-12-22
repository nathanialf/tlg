/* src/include/tlg_game_ground00ff6070.h: the ground a character stands on
 * and the segment tests against it (slot 2 of the vtables at 0x16c0890,
 * 0x16c08b8, 0x16c08e0, 0x16c29f0, 0x16c2a18 and 0x16c2a40; game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_GROUND00FF6070_H
#define TLG_GAME_GROUND00FF6070_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_frame.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_rotation.h"

extern Type00503fb0 *D_5814e08; /* the character's type, registered "CustomProxyExt" */

/* derived names: the ground a character stands on: a count at +0x57e0 (none
 * when 0), the node the ground is of at +0x57e8 (its rotation, +0x140,
 * turns the normal: 0xff64d8, 0xff64ee), a point of the ground at +0x5860 and
 * its normal at +0x58a0 (0xff64e8) */
struct Ground00ff6070 { /* derived name */
    int count;
    u8 unknown4[0x4];
    Object016b85e0 *node; /* +0x8 */
    u8 unknown10[0x70];
    Float4A point; /* +0x80 */
    u8 unknown90[0x30];
    Float4 normal; /* +0xc0 */
};

/* derived name: the component of the character's type */
struct Character00ff6070 : Object01343880 { /* derived name */
    u8 unknown34[0x57a8];
    Ground00ff6070 ground; /* +0x57e0 */
};

/* derived names: the chain from the object to the node whose character it
 * tests (+0x18, +0x10, +0x258) */
struct Owner00ff6070 { /* derived name */
    u8 unknown0[0x258];
    Object016b85e0 *node; /* +0x258 */

    /* derived name: the node's character, 0 without a node */
    Character00ff6070 *character() const
    {
        if (!node)
            return 0;
        return static_cast<Character00ff6070 *>(node->component(D_5814e08));
    }
};

struct Holder00ff6070 { /* derived name */
    u8 unknown0[0x10];
    Owner00ff6070 *owner; /* +0x10 */
};

/* derived name: what holds the joint a test is placed at (0xff62aa) */
struct Placer00ff6070 { /* derived name */
    u8 unknown0[0x8];
    const Joint013eb0a0 *joint; /* +0x8 */
};

/* derived names: an object of these classes, as the tests read it */
struct Object00ff6070 { /* derived name */
    u8 unknown0[0x18];
    Holder00ff6070 *holder; /* +0x18 */
    float reach;            /* +0x20: how near the ground's point the segment comes */
};

/* derived names: a segment from a to b, and a direction (0xff639f) */
struct Segment00ff6070 { /* derived name */
    u8 unknown0[0x10];
    Float4Data a;     /* +0x10 */
    Float4Data b;     /* +0x20 */
    Float4 direction; /* +0x30 */

    /* from a to b, the fourth word b's */
    Float4 along() const /* derived name */
    {
        return Float4(b.x - a.x, b.y - a.y, b.z - a.z, b.w);
    }
};

/* derived name: a direction copied lane by lane and turned by a rotation,
 * read back through the pointer the call returns (0xff64e8..0xff653d) */
inline Float4A turnedCopy(const Float4A &rotation, const Float4 &source)
{
    Float4A direction(source);
    return *FUN_0134b990(&rotation, &direction);
}

/* derived name: a point placed by a frame: the point copied into a local of
 * the helper's own (the frame's first slot, -0x40 at 0xff6151, which the
 * vector turned after it shares), turned in place and moved by the position,
 * then handed back (0xff6182 to 0xff61b2: the three sums stored in both, the
 * fourth word copied) */
inline Float4A placed(const Frame016c1128 &frame, const Float4A &point) /* derived name */
{
    Float4A moved(point);
    FUN_0134b990(&frame.unknown10.xyzw, &moved);
    const float x = moved.x + frame.unknown0.x;
    const float y = moved.y + frame.unknown0.y;
    const float z = moved.z + frame.unknown0.z;
    moved.x = x;
    moved.y = y;
    moved.z = z;
    return Float4A(moved.x, moved.y, moved.z, moved.w);
}

#endif
