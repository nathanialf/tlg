/* src/include/tlg_game_frames00f3bf40.h: frames kept under names and the
 * search of them that FUN_00f3bf40 and FUN_00fb33a0 inline (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FRAMES00F3BF40_H
#define TLG_GAME_FRAMES00F3BF40_H

#include "tlg_game_array.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a frame kept under a name, 0x30 bytes (the search: `lea
 * rdi, [rdi+2*rdi]; shl rdi, 4`, the frame at +0x10) */
struct NamedFrame00f3bf40 {   /* derived name */
    int name;                 /* +0x0: a name's index */
    JointFrame013eb0a0 frame; /* +0x10 */
};

/* derived names: an array of frames under names: two follow each other at
 * +0x8 and +0x20 of the object FUN_012444b0 is given */
struct FrameTable012444b0 { /* derived name */

    /* the frame under the name, or the identity: a function-local static
     * made the first time, one for the program (FUN_00f3bf40, FUN_00fb2500,
     * FUN_00fb33a0 and FUN_012444b0, of three units, share its guard at 0x5ace760), each
     * caller's copy from its own unit's VECTOR_W. The index is unsigned and
     * read as an int (`movsxd rdi, esi` each time round). The name is an int
     * by value: it is read before the array (0xf3bf71, 0xf3bf75) */
    const JointFrame013eb0a0 &frame(int name) const /* derived name */
    {
        for (unsigned i = 0; i < frames.size(); ++i)
            if (frames.at(i).name == name)
                return frames.at(i).frame;
        static const JointFrame013eb0a0 D_5ace770 = JointFrame013eb0a0::identity();
        return D_5ace770;
    }

    Array05943280<NamedFrame00f3bf40> frames; /* +0x0 */
};

/* derived names: the frames under names at +0x8 of the objects FUN_00f3bf40
 * and FUN_00fb33a0 are given */
struct Frames00f3bf40 { /* derived name */

    const JointFrame013eb0a0 &frame(int name) const /* derived name */
    {
        return table.frame(name);
    }

    u8 unknown0[0x8];
    FrameTable012444b0 table; /* +0x8 */
};

/* derived names: what slot 3 of Object016bf188 and of Object016c1f30
 * (FUN_00f3bf40, FUN_01206420) reads: its frames under names, the names of
 * the two it takes, the int and the point it hands on (the point read unaligned, `vmovups` at 0xf3c1af) */
struct Source00f3bf40 : Frames00f3bf40 { /* derived name */
    u8 unknown20[0x38];
    int name58;    /* +0x58: the frame whose position is set */
    int name5c;    /* +0x5c: the frame the point is placed by */
    int unknown60; /* +0x60: handed on with the point */
    u8 unknown64[0xc];
    Float4 point70; /* +0x70 */
};

/* derived names: the object at +0x8 of the two: a position at +0x1f0 */
struct Target00f3bf40 { /* derived name */
    u8 unknown0[0x1f0];
    Float4A position; /* +0x1f0 */
};

/* derived names: the byte at +0x208 of the record at +0x900 of the world at
 * +0x38 of the object the pointer at 0x57c9390 holds */
struct Record00f3bf40 { /* derived name */
    u8 unknown0[0x208];
    u8 unknown208; /* +0x208 */
};

struct World00f3bf40 { /* derived name */
    u8 unknown0[0x900];
    Record00f3bf40 *unknown900; /* +0x900 */
};

struct Game00f3bf40 { /* derived name */
    u8 unknown0[0x38];
    World00f3bf40 *world; /* +0x38 */
};

extern Game00f3bf40 *D_57c9390;
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

#endif
