/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a table of 130 entries of 0x30 bytes, each an int at +0x0
 * and four floats at +0x20 (10, 10, 0, 0), set by FUN_0135a070: called on
 * +0x2250 of the block Object016ab5d0's constructor fills (0x549c69) and of
 * the block at +0x258 of the object FUN_010dbbd0 resets (0x10dbc47). The
 * rest of an entry is not traced. */
struct Entry0135a070 { /* derived name */
    int unknown0;      /* +0x0 */
    u8 unknown4[0x1c];
    float unknown20[4]; /* +0x20 */
};

struct Table0135a070 { /* derived name */
    void reset();

    Entry0135a070 entries[13][10]; /* +0x0 */
};

// FUN_0135a070: the inner loop unrolled whole by the compiler; the last entry's floats stay scalar
// (the stores outside the vectorizer's chunk), in the order the chained assignments store them:
// [1] then [0], [3] then [2] (`mov [rdi+rax-8]` before `mov [rdi+rax-0xc]`)
void Table0135a070::reset() /* derived name */
{
    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 10; ++j) {
            Entry0135a070 &entry = entries[i][j];
            entry.unknown0 = 0;
            entry.unknown20[0] = entry.unknown20[1] = 10.0f;
            entry.unknown20[2] = entry.unknown20[3] = 0.0f;
        }
    }
}
