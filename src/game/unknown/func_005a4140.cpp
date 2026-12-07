/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_array.h"

/* derived names: FUN_005a4140 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1585712[30];

Name D_57fc988(D_1585712, false);

/* derived names: a 0x80-byte element of the arrays FUN_005a0730 and
 * FUN_005a10c0 fill (the file names "Ragdoll_ImmediateInvalidation"):
 * nine floats at +0x0 copied as one block (the copy's 32-byte move and
 * the word at +0x20), then two four-lane values at +0x30 and +0x40, three
 * floats at +0x50 copied as one block, and two four-lane values at +0x60
 * and +0x70 that start as this file's own VECTOR_W (its copy at 0x57fca40,
 * read as two 64-bit words and stored lane by lane). Not traced further. */
struct Element0135b560 { /* derived name */

    Element0135b560()
        : unknown0(0.0f), unknown4(0.0f), unknown8(0.0f), unknownc(0.0f), unknown10(1.0f),
          unknown14(1.0f), unknown18(0.99f), unknown1c(200.0f), unknown20(100.0f),
          unknown30(-1.0f, -1.0f, -1.0f, 1.0f), unknown40(1.0f, 1.0f, 1.0f, 1.0f), unknown50(0.2f),
          unknown54(0.3f), unknown58(1.0f),
          unknown60(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))),
          unknown70(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)))
    {
    }

    float unknown0;
    float unknown4;
    float unknown8;
    float unknownc;
    float unknown10;
    float unknown14;
    float unknown18;
    float unknown1c;
    float unknown20;   /* +0x20 */
    Float4A unknown30; /* +0x30 */
    Float4A unknown40; /* +0x40 */
    float unknown50;   /* +0x50 */
    float unknown54;   /* +0x54 */
    float unknown58;   /* +0x58 */
    Float4A unknown60; /* +0x60 */
    Float4A unknown70; /* +0x70 */
};

/* derived names: every element of the array made anew, the array's block
 * and count read again for each (`mov rsi, [rdi]` in the loop, `cmp eax,
 * [rdi+8]` at its end) */
// NONMATCHING: 187 bytes against 219, store merging from +0x30 to +0x58 only: the base stores the
// three -1.0 at +0x30 one by one, the four words at +0x3c as one 16-byte store, +0x4c, +0x50 alone and
// +0x54/+0x58 as one 8-byte store (the creator FUN_005a8340 of Object016ab9a0 holds the same values with
// FLOAT4_ONE and FLOAT_ONE, integer stores, at the place of +0x3c and +0x4c); the build merges +0x30 to
// +0x4c into one 32-byte store and +0x50/+0x54. The copy FUN_0135c240 fixes the layout (two lane-copied
// vectors at +0x30 and +0x40). Round 1600S (mini with float4_points.cpp): Object016ab9a0's flat members
// (three floats, Float4 = FLOAT4_ONE at +0x3c, FLOAT_ONE at +0x4c) give 38/41 at 219 bytes, every group
// the base's but +0x50 merged with +0x54 (the base: +0x54/+0x58 nested on one base, cookbook 27060, so a
// three-float member at +0x50), and break the matched copy FUN_0135c240 (8/51: the floats memcpy'd).
void FUN_0135b560(Array05943280<Element0135b560> &elements) /* derived name */
{
    for (unsigned i = 0; i < elements.size(); ++i)
        new (&elements[i]) Element0135b560;
}

/* derived names: every element of the array made as a copy of the value at
 * the same index of `values` */
void FUN_0135c240(Array05943280<Element0135b560> &elements,
                  const Element0135b560 *values) /* derived name */
{
    for (unsigned i = 0; i < elements.size(); ++i)
        new (&elements[i]) Element0135b560(values[i]);
}
