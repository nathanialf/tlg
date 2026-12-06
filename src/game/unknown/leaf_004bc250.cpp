/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived names: a 32-byte entry aligned to 16 (the block asked for with
 * `mov ecx, 0x10`): two names at +0x0 and +0x4, released last first by its
 * destructor, and a vector at +0x10; the rest is not traced */
struct Entry004bc250 /* derived name */
{
    Name name0; /* +0x0 */
    Name name4; /* +0x4 */
    u8 unknown8[0x8];
    Float4A unknown10; /* +0x10 */
};

/* derived names: FUN_004bc250 empties an array of those entries to a
 * capacity of 8 (tlg_game_array.h's reset() with 8: `cmp dword [r14+0xc],
 * 8`, the block asked for with `mov edx, 0x100`), out of line: called by
 * FUN_0047e690 and FUN_0048bcd0. Instantiated here, where its callers' unit
 * is not known. */
template void Array0052d740<Entry004bc250, 8>::reset();
