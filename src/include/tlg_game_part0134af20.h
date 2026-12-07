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
    AtomicRef0045c470<Object016b9108> held; /* +0x38 */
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

    void reset() /* derived name */
    {
        MemberBase013455b0::reset();
        unknowna0 = 0;
    }

    void *unknowna0; /* +0xa0 (the class's 16-byte alignment pads it to 0xb0) */
};

#endif
