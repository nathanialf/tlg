/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_simd.h"

/* derived names: an element of the first array below, 16 bytes: a counted
 * reference at +0x8. The rest is not traced. */
struct Entry01368a60 { /* derived name */
    u8 unknown0[0x8];
    Ref00503fb0<Object016b9108> object8; /* +0x8 */
};

/* derived name: an element of the second array, 0x90 bytes of 16-byte rows
 * (the block's alignment 16); not traced */
struct Record01368a60 { /* derived name */
    Vec4 rows[9];
};

/* derived names: two floats assigned together (one 8-byte store) */
struct Range01368a60 { /* derived name */

    Range01368a60() {}

    Range01368a60(float low, float high) : low(low), high(high) {}

    float low;  /* +0x0 */
    float high; /* +0x4 */
};

/* derived names: an object of the functions FUN_00704230 and FUN_00f7d610
 * (their bodies not traced): two arrays, each made room for 64 elements by
 * its constructor, and four values. */
class Object01368a60 /* derived name */
{
  public:
    Object01368a60();

  private:
    Array01343a80<Entry01368a60> entries;  /* +0x0 */
    Array01343a80<Record01368a60> records; /* +0x18 */
    int unknown30;                         /* +0x30 */
    float unknown34;                       /* +0x34 */
    Range01368a60 range38;                 /* +0x38 */
};

/* derived name: the arrays emptied to 64 elements each, then the values set */
Object01368a60::Object01368a60()
{
    entries.clear(64);
    records.clear(64);
    unknown30 = 0;
    unknown34 = 10.0f;
    range38 = Range01368a60(0.005f, 0.6f);
}
