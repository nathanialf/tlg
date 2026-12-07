/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: an element of the record's first array, 0x30 bytes: two
 * points copied lane by lane and an 8-byte word (the copy loop at 0x134ef30,
 * the block aligned 16) */
struct Entry0134ee20 { /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    u64 unknown20;     /* +0x20 */
};

/* derived names: a record of two points, three words, four arrays each after a
 * word, copied by FUN_0134ee20 (FUN_003d9300 calls it): the points lane by
 * lane, the three words at +0x20 as one value, the first three arrays through the owner their blocks'
 * headers name (`cmp edx, 0xa`), the last one through its plain copy. The
 * word at +0x8c is not copied. What they mean is not traced. */
/* derived name: three words copied as one 12-byte value (`mov eax, [r14+0x28]`
 * before the 8-byte move at +0x20: the memcpy's lowering) */
struct Words0134ee20 { /* derived name */
    u32 word[3];
};

struct Record0134ee20 { /* derived name */
    Record0134ee20(const Record0134ee20 &other);

    Float4A unknown0;                     /* +0x0 */
    Float4A unknown10;                    /* +0x10 */
    Words0134ee20 unknown20;              /* +0x20 */
    Array01343a80<Entry0134ee20> array30; /* +0x30 */
    u32 unknown48;                        /* +0x48 */
    Array01343a80<Vec4> array50;          /* +0x50 */
    u32 unknown68;                        /* +0x68 */
    Array01343a80<Vec4> array70;          /* +0x70 */
    u32 unknown88;                        /* +0x88 */
    u32 unknown8c;                        /* +0x8c */
    u32 unknown90;                        /* +0x90 */
    Array01343a80<Vec4> array98;          /* +0x98 */
};

/* FUN_0134ee20 */
Record0134ee20::Record0134ee20(const Record0134ee20 &other)
    : unknown0(other.unknown0), unknown10(other.unknown10), unknown20(other.unknown20),
      array30(other.array30, Array01343a80<Entry0134ee20>::Owned()), unknown48(other.unknown48),
      array50(other.array50, Array01343a80<Vec4>::Owned()), unknown68(other.unknown68),
      array70(other.array70, Array01343a80<Vec4>::Owned()), unknown88(other.unknown88),
      unknown90(other.unknown90), array98(other.array98)
{
}
