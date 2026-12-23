/* src/include/tlg_game_part0134af20.h: two pairs of classes whose
 * constructors put them in their empty state through the same reset at
 * each level (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PART0134AF20_H
#define TLG_GAME_PART0134AF20_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00503860.h"

/* derived names: the object a part's result holds (+0x38 of the result,
 * +0x68 of the part): an int at +0x30 that is set while the part's point
 * holds (PointingCamera's FUN_00691620 tests it through the part of its
 * third Object016cb358, 0x6917d0); not traced otherwise */
class Holder0134af20 : public Object016b9108 /* derived name */
{
    u8 unknown24[0xc];

  public:
    int unknown30; /* +0x30 */
};

/* derived name: the point `t` of the way from one point to another: the
 * second one read whole and moved back toward the first lane by lane, the
 * first one's w kept (0x6917ed, 0x691862), as FUN_013a0850 has it between two
 * keys (0x13a0993 to 0x13a09e6) */
inline Float4 lerpPoint(const Float4A &from, const Float4A &to, float t)
{
    Float4 point = to.unaligned();
    point.x = (point.x - from.x) * t + from.x;
    point.y = (point.y - from.y) * t + from.y;
    point.z = (point.z - from.z) * t + from.z;
    point.w = from.w;
    return point;
}

/* derived names: what a query of the scene's slot 17 fills in, 0x40 bytes:
 * two vectors, the fraction along the ray (-1 from the reset), an int, the
 * hit's surface and index (Hit00503860) and a counted reference (emptied by
 * the reset). Copied member by member in line (FUN_00502860: the vectors
 * aligned, the 16 bytes from +0x28 unaligned, the reference by exchange). */
struct Result0134af20 { /* derived name */

    Result0134af20 &operator=(const Result0134af20 &other)
    {
        unknown0 = other.unknown0;
        unknown10 = other.unknown10;
        fraction = other.fraction;
        unknown24 = other.unknown24;
        hit = other.hit;
        held = other.held;
        return *this;
    }

    Float4A unknown0;                       /* +0x0 */
    Float4A unknown10;                      /* +0x10 */
    float fraction;                         /* +0x20 */
    int unknown24;                          /* +0x24 */
    Hit00503860 hit;                        /* +0x28 */
    AtomicRef0045c470<Holder0134af20> held; /* +0x38 */
};

/* derived names: the base of Part0134af20: a float at +0x50 and a counted
 * reference at +0x68, exchanged for none by its reset. Its constructor
 * resets it after the reference's own null (`mov qword [r14+0x68], 0`
 * before the float at 0x134af32, the first exchange expecting null). */
class PartBase0134af20 /* derived name */
{
  public:
    PartBase0134af20()
    {
        reset();
    }

    void reset() /* derived name */
    {
        result30.fraction = -1.0f;
        result30.held.clear();
    }

    /* derived names: whether the part holds a point: the result's fraction
     * within [0, 1] (the reset makes it -1) and the object it holds with
     * its int at +0x30 set (0x6917a6 to 0x6917d4) */
    bool holdsPoint() const /* derived name */
    {
        if (result30.fraction < 0.0f || result30.fraction > 1.0f)
            return false;
        const Holder0134af20 *holder = result30.held.get();
        return holder && holder->unknown30 != 0;
    }

    /* derived names: the point that far from the first row to the second
     * (0x691862) */
    Float4 point() const /* derived name */
    {
        return lerpPoint(rotation0, rotation10, result30.fraction);
    }

    /* +0x0 to +0x30: two rotations made (0, 0, 0, 1) and a position set to
     * the unit's VECTOR_W when a pool hands the part out (FUN_002d8800); the
     * constructors leave them */
    Float4A rotation0;  /* +0x0 (derived name) */
    Float4A rotation10; /* +0x10 (derived name) */
    Float4A position20; /* +0x20 (derived name) */

    /* +0x30: what a query fills in (FUN_00502860 reads the fraction, the
     * surface and its index, and copies the whole) */
    Result0134af20 result30;
};

/* derived names: 0x80 bytes (`mov edi, 0x80` before operator new and the
 * constructor's call at 0x2c3b3e and 0x2d8838); its own reset is the
 * base's and the pointer at +0x70 cleared. The constructor, FUN_0134af20,
 * runs both resets in turn. */
class Part0134af20 : public PartBase0134af20 /* derived name */
{
  public:
    Part0134af20(); /* FUN_0134af20 */

    void reset() /* derived name */
    {
        PartBase0134af20::reset();
        unknown70 = 0;
    }

  private:
    void *unknown70; /* +0x70 */
    u8 unknown78[0x8];
};

/* derived names: the base of Member013455b0: two rotations and a
 * Record00503860 at +0x20 (tlg_game_record00503860.h), whose float (+0x30),
 * int (+0x34), pointer (+0x80) and counted reference (+0x98) its reset
 * sets, the reference exchanged for none; its constructor resets it after
 * the reference's own null (`mov qword [r14+0x98], 0` at 0x13455c2) */
class MemberBase013455b0 /* derived name */
{
  public:
    MemberBase013455b0()
    {
        reset();
    }

    void reset() /* derived name */
    {
        record20.unknown10 = -1.0f;
        record20.unknown78.clear();
        record20.unknown60 = 0;
        record20.unknown14 = -1;
    }

    /* +0x0 and +0x10: two rotations made (0, 0, 0, 1) when a pool hands
     * the member out (FUN_002d9eb0: one 32-byte store), as
     * PartBase0134af20's; the constructors leave them. The class is 16-byte
     * aligned: an array of them made with new[] carries a 16-byte cookie
     * (0xaa3b5c: the count at -8, the block at -0x10 given to operator
     * delete[]) and the holders keep them at 16-byte offsets (0x16b1e98's
     * at +0x290, +0x390, +0x5c20) */
    Float4A rotation0;       /* +0x0 (derived name) */
    Float4A rotation10;      /* +0x10 (derived name) */
    Record00503860 record20; /* +0x20 */

    /* what a query fills in, taken over from another one member by member,
     * inline (the world's batch of queries, FUN_00f51450 and its eleven
     * copies: the vector at +0x20, the float and the int, the 64 bytes
     * from +0x40 as two 32-byte moves, the pointer, the 16 bytes from
     * +0x88, then the reference by exchange): FUN_00503860's copy, written
     * out where the batch takes it */
    void takeResult(const MemberBase013455b0 &other) /* derived name */
    {
        record20.unknown0 = other.record20.unknown0;
        record20.unknown10 = other.record20.unknown10;
        record20.unknown14 = other.record20.unknown14;
        record20.unknown20 = other.record20.unknown20;
        record20.unknown60 = other.record20.unknown60;
        record20.unknown68 = other.record20.unknown68;
        record20.unknown78 = other.record20.unknown78;
    }
};

/* derived names: 0xb0 bytes (five of them at +0xa0 of Object016a8228,
 * tlg_game_object016a8228.h); its own reset is the base's and the pointer
 * at +0xa0 cleared; the constructor, FUN_013455b0 (44 callers), runs both
 * resets in turn. */
class Member013455b0 : public MemberBase013455b0 /* derived name */
{
  public:
    Member013455b0(); /* FUN_013455b0 */

    /* FUN_01347e20: a function of its own (the append FUN_0035afe0 ends in a
     * jump to it, FUN_00359e50 calls it over 192 members, 0x35a42c), in line
     * where the member copied is one of the caller's own frame (0x35a45e,
     * 0x35a652) */
    Member013455b0(const Member013455b0 &other)
        : MemberBase013455b0(other), unknowna0(other.unknowna0)
    {
    }

    void reset() /* derived name */
    {
        MemberBase013455b0::reset();
        unknowna0 = 0;
    }

    void *unknowna0; /* +0xa0 (the class's 16-byte alignment pads it to 0xb0) */
};

#endif
