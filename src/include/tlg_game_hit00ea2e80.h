/* src/include/tlg_game_hit00ea2e80.h: what the game keeps of a ray's
 * closest hit (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_HIT00EA2E80_H
#define TLG_GAME_HIT00EA2E80_H

#include "tlg_game_node.h"
#include "tlg_hk_reflect.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: what a resource's kind (+0x80) is read from */
struct Format00ea30f0 { /* derived name */
    u8 unknown0[0x80];
    int kind; /* +0x80 */
};

/* derived names: the key FUN_00eac420 is given: two words of the resource,
 * its flags from the resource's kind (FUN_00eac420 writes +0x8), and -1 */
struct Key00ea30f0 { /* derived name */
    u32 unknown0;
    u32 unknown4;
    u32 flags; /* +0x8 */
    s32 unknown0c;
};

/* derived names: a counted resource, its two words at +0x5c and its format
 * at +0x68 */
class Resource00ea30f0 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 unknown0c[0x5c - 0xc];
    u32 unknown5c; /* +0x5c */
    u32 unknown60; /* +0x60 */
    u8 unknown64[0x4];
    Format00ea30f0 *format; /* +0x68 */

    /* derived name: the key of the resource, its flags from its format's
     * kind (0x40, 0x800, 0x200 and 0x1000 for 5 to 8, 0xc0 for 500) */
    Key00ea30f0 key() const
    {
        Key00ea30f0 key = {unknown5c, unknown60, 0, -1};
        if (format) {
            switch (format->kind) {
            case 5:
                key.flags = 0x40;
                break;
            case 6:
                key.flags = 0x800;
                break;
            case 7:
                key.flags = 0x200;
                break;
            case 8:
                key.flags = 0x1000;
                break;
            case 500:
                key.flags = 0xc0;
                break;
            }
        }
        return key;
    }
};

/* derived names: what a body's user data (hknpBody::userData) points to:
 * its resource at +0x20 */
struct Holder00ea30f0 { /* derived name */
    u8 unknown0[0x20];
    Resource00ea30f0 *resource; /* +0x20 */
};

/* derived names: a point: x, y, z and a w of one; 16-byte aligned: the
 * locked array of Object00ea2e80 is reallocated with an alignment of 16
 * (FUN_00ea3d50: `mov ecx, 0x10` at 0xea3e59) and its copy skips the eight
 * bytes at +0x18 (0xea43ba to 0xea43c6, then +0x20) */
struct alignas(16) Point00ea30f0 { /* derived name */
    float x, y, z, w;

    Point00ea30f0() {}

    /* lane by lane, as Float4A's (tlg_math.h): the array's copy of an entry
     * moves each point as four dwords (0xea4388 to 0xea443e) where the
     * words around them go in 8- and 24-byte blocks */
    Point00ea30f0(const Point00ea30f0 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    void set(Vec4 v)
    {
        x = component<0>(v);
        y = component<1>(v);
        z = component<2>(v);
        w = 1.0f;
    }
};

/* derived names: the object FUN_00ea2e80 sets from a closest hit: the hit's
 * normal and fraction, FUN_00eac420's word, three points and its word at
 * +0x8, the resource's key and the resource held */
struct Object00ea2e80 { /* derived name */

    /* no hit: the fraction -1, the resource let go, the words cleared
     * (FUN_00e9afa0's first stores, 0xe9afd2 to 0xe9b071) */
    void clear() /* derived name */
    {
        fraction = -1.0f;
        resource.clear();
        unknown60 = 0;
        unknown14 = -1;
    }

    Point00ea30f0 normal;
    float fraction; /* +0x10 */
    int unknown14;
    Point00ea30f0 unknown20; /* +0x20 */
    Point00ea30f0 unknown30;
    Point00ea30f0 unknown40;
    Point00ea30f0 unknown50;
    u64 unknown60;
    Key00ea30f0 key;                             /* +0x68 */
    AtomicRef0045c470<Counted00c14bc0> resource; /* +0x78 */
};

/* derived name: the object set from the hit and the body it names
 * (leaf_00ea30f0.cpp) */
void FUN_00ea2e80(Object00ea2e80 *self, const hknpBody *bodies,
                  const hknpClosestHitCollector *collector); /* derived name */

#endif
