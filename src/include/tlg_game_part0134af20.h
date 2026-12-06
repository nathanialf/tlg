/* src/include/tlg_game_part0134af20.h: two pairs of classes whose
 * constructors put them in their empty state through the same reset at
 * each level (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PART0134AF20_H
#define TLG_GAME_PART0134AF20_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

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
        unknown50 = -1.0f;
        held68.clear();
    }

    /* +0x0 to +0x30: two rotations made (0, 0, 0, 1) and a position set to
     * the unit's VECTOR_W when a pool hands the part out (FUN_002d8800); the
     * constructors leave them */
    Float4A rotation0;  /* +0x0 (derived name) */
    Float4A rotation10; /* +0x10 (derived name) */
    Float4A position20; /* +0x20 (derived name) */

  private:
    u8 unknown30[0x20];

  protected:
    float unknown50; /* +0x50 */

  private:
    u8 unknown54[0x14];

  protected:
    AtomicRef0045c470<Object016b9108> held68; /* +0x68 */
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

/* derived names: the base of Member013455b0: a float at +0x30, an int at
 * +0x34, a pointer at +0x80 and a counted reference at +0x98, exchanged for
 * none by its reset; its constructor resets it after the reference's own
 * null (`mov qword [r14+0x98], 0` at 0x13455c2) */
class MemberBase013455b0 /* derived name */
{
  public:
    MemberBase013455b0()
    {
        reset();
    }

    void reset() /* derived name */
    {
        unknown30 = -1.0f;
        held98.clear();
        unknown80 = 0;
        unknown34 = -1;
    }

    /* +0x0 and +0x10: two rotations made (0, 0, 0, 1) when a pool hands
     * the member out (FUN_002d9eb0: one 32-byte store), as
     * PartBase0134af20's; the constructors leave them. The class is 16-byte
     * aligned: an array of them made with new[] carries a 16-byte cookie
     * (0xaa3b5c: the count at -8, the block at -0x10 given to operator
     * delete[]) and the holders keep them at 16-byte offsets (0x16b1e98's
     * at +0x290, +0x390, +0x5c20) */
    Float4A rotation0;  /* +0x0 (derived name) */
    Float4A rotation10; /* +0x10 (derived name) */

    /* what a query fills in, taken over from another one field by field
     * (the world's batch of queries, FUN_00f51450 and its eleven copies:
     * the vector at +0x20, the float and the int, the 64 bytes from +0x40
     * as two 32-byte moves, the pointer, the 16 bytes from +0x88, then the
     * reference by exchange) */
    void takeResult(const MemberBase013455b0 &other) /* derived name */
    {
        unknown20 = other.unknown20;
        unknown30 = other.unknown30;
        unknown34 = other.unknown34;
        unknown40 = other.unknown40;
        unknown80 = other.unknown80;
        unknown88 = other.unknown88;
        held98 = other.held98;
    }

  protected:
    Float4A unknown20; /* +0x20 */
    float unknown30;   /* +0x30 */
    int unknown34;     /* +0x34 */

  private:
    u8 unknown38[0x8];

    /* derived names: the 64 bytes at +0x40 and the 16 at +0x88, copied
     * whole (unaligned moves: no 16-byte alignment of their own); not
     * traced */
    struct Words40 {
        u32 words[16];
    };

    struct Words88 {
        u32 words[4];
    };

    Words40 unknown40; /* +0x40 */

  protected:
    void *unknown80; /* +0x80 */

  private:
    Words88 unknown88; /* +0x88 */

  protected:
    AtomicRef0045c470<Object016b9108> held98; /* +0x98 */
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

  private:
    void *unknowna0; /* +0xa0 */
    u8 unknowna8[0x8];
};

#endif
