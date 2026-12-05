/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the 0x90-byte element of the arrays FUN_00795340 and
 * FUN_007962f0 copy: eight 16-byte aligned points copied lane by lane, then
 * a vector moved whole (`vmovaps` at +0x80); the fields are not traced */
struct Record00796d90 { /* derived name */
    Float4A unknown0;   /* +0x0 */
    Float4A unknown10;  /* +0x10 */
    Float4A unknown20;  /* +0x20 */
    Float4A unknown30;  /* +0x30 */
    Float4A unknown40;  /* +0x40 */
    Float4A unknown50;  /* +0x50 */
    Float4A unknown60;  /* +0x60 */
    Float4A unknown70;  /* +0x70 */
    Vec4 unknown80;     /* +0x80 */
};

/* FUN_00796d90: the array made a copy of another (emptied, the capacity
 * made the other's count, each element copy-constructed) */
// NONMATCHING: the reallocation's two reads only (whole module, 121/123): the base reads the
// allocator index (`mov edx, [rbx+0x10]`) before the block (`mov rsi, [rbx]`), this build the
// block first: the owner-first class of 0xfbb4b0 and 0x3431f0 (tlg_game_array.h clear(size))
template void Array05943280<Record00796d90>::operator=(const Array05943280<Record00796d90> &);
