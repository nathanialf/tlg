/* src/include/tlg_game_object016a8650.h: the class whose vtable is at 0x16a8650
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8650_H
#define TLG_GAME_OBJECT016A8650_H

#include "tlg_game_array.h"
#include "tlg_game_entry00c8b0d0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

struct Object003319f0; /* func_00332190.cpp */

/* derived names: the class whose vtable is at 0x16a8650
 * (config/vtables.derived.base.txt, stored by FUN_0032e7e0 FUN_0032ed50), 0x27b0 bytes
 * (`mov edi, 0x27b0` before operator new in its creator FUN_00326ab0),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_0032e7e0 is not written. Its fields are traced where its destructor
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
    int unknown24; /* +0x24 */
    u8 unknown28[0x4];
    int unknown2c; /* +0x2c */
    int unknown30; /* +0x30 */
    int unknown34; /* +0x34 */
    int unknown38; /* +0x38 */
    int unknown3c; /* +0x3c */
    int unknown40; /* +0x40 */
    int unknown44; /* +0x44 */
    int unknown48; /* +0x48 */
    int unknown4c; /* +0x4c */
    u8 unknown50[0x10];
    float unknown60; /* +0x60 */
    u8 unknown64[0xc];
    int unknown70; /* +0x70 */
    int unknown74; /* +0x74 */
    int unknown78; /* +0x78 */
    u8 unknown7c[0x4];
    int unknown80; /* +0x80 */
    Name name84;   /* +0x84: not traced */
    u8 unknown88[0x18];
    Float4A unknownA0; /* +0xa0: aligned (`vmovaps` at 0x32f11d) */
    int unknownB0;     /* +0xb0: -1 from the constructor and reset() */
    u8 unknownB4[0x1c];
    Float4 unknownD0; /* +0xd0 */
    u64 unknownE0;    /* +0xe0 */
    u8 unknownE8[0x8];
    /* +0xf0 and +0x1380: two sets of 27 records, each record's reference at
     * +0x98 dropped, last record first */
    Entry00c8b0d0 entriesF0[27];
    Entry00c8b0d0 entries1380[27];
    int unknown2610; /* +0x2610 */
    u8 unknown2614[0x4];
    /* +0x2618: an array whose elements have no destructor (the block given
     * back only; the constructor makes its capacity 27); the element type is
     * not traced */
    Array05943280<u32> unknown2618;
    int unknown2630; /* +0x2630 */
    u8 unknown2634[0x3c];
    float unknown2670; /* +0x2670: -1.0 from the constructor and reset() */
    int unknown2674;   /* +0x2674: -1 from the constructor and reset() */
    u8 unknown2678[0x48];
    u64 unknown26c0; /* +0x26c0 */
    u8 unknown26c8[0x10];
    /* +0x26d8: a counted reference another thread may replace: reset()
     * empties it by compare-and-swap (0x32f180) */
    AtomicRef0045c470<Object016b9108> held26d8;
    u64 unknown26e0; /* +0x26e0 */
    u8 unknown26e8[0x8];
    Float4A unknown26f0; /* +0x26f0 */
    Name name2700;       /* +0x2700: not traced */
    u8 unknown2704[0x1c];
    /* +0x2720, +0x2730: the point at +0x26f0 and the holder's position when
     * release() finds the holder linked, else zero */
    Float4A unknown2720;
    Float4A unknown2730;
    u8 unknown2740[0x38];
    /* +0x2778: how far ahead of the joint FUN_00331ba0 places its point,
     * by the stage at +0x24 of the object at +0x8f8 of D_57c9390's member
     * at +0x38 (0, 1 and 2) */
    float reach2778[3];
    u8 unknown2784[0x2c];
};

#endif
