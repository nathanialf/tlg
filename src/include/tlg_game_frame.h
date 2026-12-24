/* src/include/tlg_game_frame.h: two vectors the game keeps together, the
 * first zero and the second the w axis from the constructor (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FRAME_H
#define TLG_GAME_FRAME_H

#include "tlg_simd.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"

/* derived names: the constructor stores the cleared register, then the
 * including unit's own VECTOR_W, read again after every store before it
 * (FUN_010644d0: `vmovaps [rbx+0x250], xmm1` of the cleared register, then
 * the unit's VECTOR_W at +0x260; the element constructors of FUN_013d28a0,
 * FUN_013fb310 and FUN_013fa8d0). Not traced further. */
struct Frame016c1128 { /* derived name */

    /* the rotation a copy of the constant whole, as FrameValue013fac20's: fourteen local frames made in a row read
     * VECTOR_W anew for each (0x1131779 to 0x1131a23), where a value loaded as one vector is read once and kept */
    Frame016c1128() : unknown0(0.0f, 0.0f, 0.0f, 0.0f)
    {
        unknown10.xyzw = VECTOR_W.floats();
    }

    /* copied and assigned member by member, each a whole aligned vector
     * move: two 16-byte moves, never one 32-byte one (FUN_010f1150 copies a
     * record's frame into an escaping local at 0x10f11a3 and the object's
     * frame at 0x10f1270, and assigns FUN_00f861d0's result at 0x10f1718;
     * FUN_01459de0 assigns at 0x145a0d5); a compiler's copy would be one
     * 32-byte move (`vmovups ymm`), and the rotation's own copy constructor
     * copies it lane by lane (FUN_01459de0 at 0x145a122) */
    Frame016c1128(const Frame016c1128 &o)
    {
        unknown0 = o.unknown0;
        unknown10 = o.unknown10;
    }

    /* from a position and a rotation read as four plain floats, each copied
     * lane by lane, a lane loaded and stored in turn: the position's w and
     * the rotation's first three lanes one run of integers, the rotation's
     * w loaded after the run is stored (FUN_013e73c0: `vmovups [rbp-0x64]`,
     * then `mov eax, [rbx+r12+0x1c]` and `mov [rbp-0x54], eax`), the lanes
     * read at four-byte alignment, never widened (cookbook 36947) */
    Frame016c1128(const Float4Data &position, const Float4Data &rotation)
        : unknown0(position), unknown10(rotation)
    {
    }

    /* from a position and a rotation held as aligned vectors, each member
     * assigned whole (Float4A's own assignment: one 16-byte copy through
     * the member's address, which stays live for the stores after it:
     * FUN_01401a00 builds its result so, the rotation's VECTOR_W copied at
     * 0x1401a98..0x1401aa0, its address kept (`lea rbx`, 0x1401d38) for the
     * store at 0x1401f33), as
     * JointFrame013eb0a0's constructor (tlg_game_joint013eb0a0.h) */
    Frame016c1128(const Float4A &position, const Float4A &rotation)
    {
        unknown0 = position;
        unknown10.xyzw = rotation;
    }

    Frame016c1128 &operator=(const Frame016c1128 &o)
    {
        unknown0 = o.unknown0;
        unknown10 = o.unknown10;
        return *this;
    }

    /* back to what the constructor makes, stored in the same order, the
     * unit's VECTOR_W read after the zero is stored (FUN_01353240) */
    void reset() /* derived name */
    {
        unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        _mm_store_ps(&unknown10.xyzw.x, VECTOR_W.v);
    }

    /* the second vector back to the unit's VECTOR_W, its lanes copied one
     * by one from a copy of it: two 64-bit loads of VECTOR_W and four 32-bit
     * stores (the last loop of FUN_013ef390 and its copies, after
     * the zero is stored through the array's element again, which reads
     * the array's block again; cookbook 3300) */
    void resetSecond() /* derived name */
    {
        const Float4A unit(VECTOR_W);
        unknown10.xyzw.x = unit.x;
        unknown10.xyzw.y = unit.y;
        unknown10.xyzw.z = unit.z;
        unknown10.xyzw.w = unit.w;
    }

    /* +0x0: zero from the constructor; four aligned floats, read whole
     * (FUN_01408960 copies it out with `vmovaps xmm0, [r9]` at 0x1408a7e) */
    Float4A unknown0;
    /* +0x10: VECTOR_W from the constructor (one aligned vector store); four
     * aligned floats, the class FUN_0134b990, FUN_00616e70 and FUN_013533f0
     * take it as (FUN_01459de0: the frame's +0x10 handed to them, 0x145a151,
     * 0x145a1ba, 0x145a2db) */
    Quaternion unknown10;
};

#endif
