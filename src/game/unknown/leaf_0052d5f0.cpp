/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: a 16-byte entry, a counted reference at +8 (`shl rax, 4;
 * mov r15, [rcx+rax+8]`); the first eight bytes are not traced */
struct Entry0052d5f0 /* derived name */
{
    u64 unknown0;
    Ref00503fb0<Object016b9108> held8; /* +8 */
};

/* derived names: FUN_0052d5f0 empties an array of those entries to a
 * capacity of 64 (tlg_game_array.h's reset() with 64: the block asked for
 * with `mov edx, 0x400`), out of line: eleven calls in FUN_01354fe0 and two
 * in FUN_005897a0. Instantiated here, where its callers' unit is not known. */
template void Array0052d740<Entry0052d5f0, 64>::reset();
