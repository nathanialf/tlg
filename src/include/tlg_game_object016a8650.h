/* src/include/tlg_game_object016a8650.h: the class whose vtable is at 0x16a8650
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8650_H
#define TLG_GAME_OBJECT016A8650_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

struct Object003319f0; /* func_00332190.cpp */

/* derived names: an element of the array at +0x2618 of Object016a8650,
 * 0x20 bytes aligned 16 (the constructor's clear(27) asks for 0x360 bytes
 * aligned 0x10): the point's four lanes, a float and an int, stored one
 * by one where FUN_0032faa0 appends one (0x3312a3 to 0x3312bb) */
struct Point0032faa0 /* derived name */
{
    Float4A point0;  /* +0x0 */
    float unknown10; /* +0x10: compared with 0.0 (0x331306) */
    int unknown14;   /* +0x14 */
};

/* derived names: the class whose vtable is at 0x16a8650
 * (config/vtables.derived.base.txt, stored by FUN_0032e7e0 FUN_0032ed50), 0x27b0 bytes
 * (`mov edi, 0x27b0` before operator new in its creator FUN_00326ab0),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_0032e7e0 (leaf_0032ed50.cpp) sets its fields; its destructor
 * FUN_0032ed50, the key function (leaf_0032ed50.cpp), tears them down,
 * last first. */
class Object016a8650 : public Object016b9108 /* derived name */
{
  public:
    Object016a8650(const Name &name); /* FUN_0032e7e0 */
    virtual ~Object016a8650();

    void reset(); /* derived name: FUN_0032f0b0, leaf_0032f0b0.cpp */

    /* derived name: FUN_00331ba0, func_00332190.cpp */
    void placeAhead(const Object003319f0 *holder);

    /* whether the holder is linked (nonzero), func_00332190.cpp; not
     * written, so it keeps its address for a name */
    int FUN_0032f230(const Object003319f0 *holder) const;

    /* derived name: FUN_0032f430, func_00332190.cpp */
    void release(Object003319f0 *holder);

  private:
    /* +0x24 to +0xe8: the constructor's values, in declaration order */
    int unknown24;    /* +0x24 */
    int unknown28;    /* +0x28 */
    int unknown2c;    /* +0x2c */
    int unknown30;    /* +0x30 */
    int unknown34;    /* +0x34 */
    int unknown38;    /* +0x38 */
    int unknown3c;    /* +0x3c */
    float unknown40;  /* +0x40: -1.0 from the constructor */
    int unknown44;    /* +0x44 */
    int unknown48;    /* +0x48 */
    int unknown4c;    /* +0x4c */
    Float4 unknown50; /* +0x50 */
    float unknown60;  /* +0x60 */
    int unknown64;    /* +0x64 */
    int unknown68;    /* +0x68 */
    int unknown6c;    /* +0x6c */
    int unknown70;    /* +0x70 */
    int unknown74;    /* +0x74 */
    int unknown78;    /* +0x78 */
    int unknown7c;    /* +0x7c */
    int unknown80;    /* +0x80 */
    Name name84;      /* +0x84 */
    float unknown88;  /* +0x88: 4.0 from the constructor */
    u8 unknown8c[0x4];
    Float4 unknown90;  /* +0x90 */
    Float4A unknownA0; /* +0xa0: aligned (`vmovaps` at 0x32f11d) */
    int unknownB0;     /* +0xb0: -1 from the constructor and reset() */
    u8 unknownB4[0xc];
    Float4 unknownC0; /* +0xc0 */
    Float4 unknownD0; /* +0xd0 */
    u64 unknownE0;    /* +0xe0 */
    u8 unknownE8[0x8];
    /* +0xf0 and +0x1380: two sets of 27 members, each made by
     * FUN_013455b0 (the constructor's 54 calls, 0xb0 apart), each one's
     * reference at +0x98 dropped by the destructor, last first */
    Member013455b0 entriesF0[27];
    Member013455b0 entries1380[27];
    int unknown2610; /* +0x2610 */
    u8 unknown2614[0x4];
    /* +0x2618: the points FUN_0032faa0 appends; the constructor empties
     * it with a capacity of 27 (clear(27), inline: 0x32ec01) */
    Array01343a80<Point0032faa0> points2618;
    int unknown2630; /* +0x2630 */
    u8 unknown2634[0xc];
    /* +0x2640: made by FUN_013455b0, then reset again at the end of the
     * constructor and by reset() (+0x2670 -1.0, the reference at +0x26d8
     * emptied by compare-and-swap, +0x26c0 0, +0x2674 -1, +0x26e0 0) */
    Member013455b0 member2640;
    Float4A unknown26f0; /* +0x26f0 */
    Name name2700;       /* +0x2700 */
    u8 unknown2704[0xc];
    Float4A unknown2710; /* +0x2710 */
    /* +0x2720, +0x2730: the point at +0x26f0 and the holder's position when
     * release() finds the holder linked, else zero */
    Float4A unknown2720;
    Float4A unknown2730;
    /* +0x2740 to +0x27ac: the constructor's constants */
    Float4A unknown2740;
    float unknown2750;
    float unknown2754;
    float unknown2758;
    float unknown275c;
    float unknown2760;
    float unknown2764;
    float unknown2768;
    float unknown276c;
    float unknown2770;
    float unknown2774;
    /* +0x2778: how far ahead of the joint FUN_00331ba0 places its point,
     * by the stage at +0x24 of the object at +0x8f8 of D_57c9390's member
     * at +0x38 (0, 1 and 2) */
    float reach2778[3];
    float unknown2784;
    float unknown2788;
    float unknown278c;
    float unknown2790;
    float unknown2794;
    float unknown2798;
    float unknown279c;
    float unknown27a0;
    float unknown27a4;
    int unknown27a8;
    float unknown27ac;
};

#endif
