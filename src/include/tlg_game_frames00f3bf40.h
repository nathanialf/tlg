/* src/include/tlg_game_frames00f3bf40.h: frames kept under names and the
 * search of them that FUN_00f3bf40 and FUN_00fb33a0 inline (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FRAMES00F3BF40_H
#define TLG_GAME_FRAMES00F3BF40_H

#include "tlg_game_array.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_name.h"

/* derived names: a frame kept under a name, 0x30 bytes (the search: `lea
 * rdi, [rdi+2*rdi]; shl rdi, 4`, the frame at +0x10) */
struct NamedFrame00f3bf40 {   /* derived name */
    Name name;                /* +0x0 */
    JointFrame013eb0a0 frame; /* +0x10 */
};

/* derived names: the frames under names at +0x8 of the objects FUN_00f3bf40
 * and FUN_00fb33a0 are given */
struct Frames00f3bf40 { /* derived name */

    /* the frame under the name, or the identity: a function-local static
     * made the first time, one for the program (FUN_00f3bf40 and
     * FUN_00fb33a0, of two units, share its guard at 0x5ace760), each
     * caller's copy from its own unit's VECTOR_W. The index is unsigned and
     * read as an int (`movsxd rdi, esi` each time round) */
    const JointFrame013eb0a0 &frame(const Name &name) const /* derived name */
    {
        for (unsigned i = 0; i < frames.size(); ++i)
            if (frames.at(i).name == name)
                return frames.at(i).frame;
        static const JointFrame013eb0a0 D_5ace770 = JointFrame013eb0a0::identity();
        return D_5ace770;
    }

    u8 unknown0[0x8];
    Array05943280<NamedFrame00f3bf40> frames; /* +0x8 */
};

#endif
