/* src/include/tlg_game_object016a86d8.h: the class whose vtable is at
 * 0x16a86d8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A86D8_H
#define TLG_GAME_OBJECT016A86D8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: a 64-byte entry of Member0033a440's array, 16-byte
 * aligned (its block is asked for with alignment 16): an int and a byte,
 * two vectors and a byte after the first, all zero from its constructor
 * (the loop at 0x33a530). Their meaning is not traced. */
struct Entry0033a440 /* derived name */
{
    /* the second vector one store of its own, before the first and the
     * byte after it (`vmovaps [rdx+rcx+0x30]` at 0x33a548, then +0x10
     * and the byte at +0x20, cleared together) */
    Entry0033a440()
    {
        unknown0 = 0;
        unknown4 = 0;
        unknown10 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown20 = 0;
        unknown30 = _mm_setzero_ps();
    }

    int unknown0;      /* +0x0 */
    u8 unknown4;       /* +0x4 */
    Float4A unknown10; /* +0x10 */
    u8 unknown20;      /* +0x20 */
    Vec4 unknown30;    /* +0x30 */
};

/* derived names: three words Member0033a440's constructor clears as one
 * piece of its own, eight-byte aligned (`vmovups [rbx+0x30]` and the word
 * at +0x40, before the array's count is cleared): cleared by a member of
 * their own, compiled before it is inlined. Their meaning is not traced. */
struct Triple0033a440 /* derived name */
{
    void clear() /* derived name */
    {
        unknown0 = 0;
        unknown8 = 0;
        unknown10 = 0;
    }

    u64 unknown0;  /* +0x0 */
    u64 unknown8;  /* +0x8 */
    u64 unknown10; /* +0x10 */
};

/* derived names: a 0x70-byte part of Object016a86d8, nine of them from
 * +0x40, each built by its constructor FUN_0033a440 (leaf_0033a440.cpp):
 * an empty box at +0x10 (1e9 and -1e9 with w 1) and an array of 64-byte
 * entries at +0x48 made one entry long. The array's block is released
 * where the holder's destructor tears the parts down. The rest is traced
 * only as the constructor's zeros. */
class Member0033a440 /* derived name */
{
  public:
    Member0033a440(); /* 0x33a440, its row named after it (D15) */

  private:
    u64 unknown0;                           /* +0x0 */
    int unknown8;                           /* +0x8 */
    Float4A min10;                          /* +0x10 (derived name) */
    Float4A max20;                          /* +0x20 (derived name) */
    Triple0033a440 unknown30;               /* +0x30 */
    Array002e2940<Entry0033a440> entries48; /* +0x48, its own int at +0x5c */
    int unknown60;                          /* +0x60 */
    u8 unknown64[0x4];
    int unknown68; /* +0x68 */
};

/* derived names: the class whose vtable is at 0x16a86d8
 * (config/vtables.derived.base.txt, stored by FUN_0033c780 FUN_0033c850), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Nine parts from +0x40;
 * its own fields after them are traced where the constructor sets them. */
class Object016a86d8 : public Object016b9108 /* derived name */
{
  public:
    Object016a86d8(const Name &name); /* FUN_0033c780 */
    virtual ~Object016a86d8();

  private:
    u8 unknown24[0x1c];
    Member0033a440 part40;  /* +0x40 */
    Member0033a440 partb0;  /* +0xb0 */
    Member0033a440 part120; /* +0x120 */
    Member0033a440 part190; /* +0x190 */
    Member0033a440 part200; /* +0x200 */
    Member0033a440 part270; /* +0x270 */
    Member0033a440 part2e0; /* +0x2e0 */
    Member0033a440 part350; /* +0x350 */
    Member0033a440 part3c0; /* +0x3c0 */
    int unknown430;         /* +0x430: 20 from the constructor */
    float unknown434;       /* +0x434: 2 from the constructor */
    int unknown438[3];      /* +0x438: zero from the constructor */
    int unknown444;         /* +0x444: 24 from the constructor */
    float unknown448;       /* +0x448: 2 from the constructor */
    int unknown44c;         /* +0x44c: zero from the constructor */
    int unknown450;         /* +0x450: zero from the constructor */
    int unknown454;         /* +0x454: zero from the constructor */
    u8 unknown458[0x8];     /* the rest of the 0x460 bytes the creator allocates; not traced */
};

#endif
