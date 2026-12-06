/* src/include/tlg_game_array01368c90.h: two members the classes at
 * 0x16cb738 and 0x16cb788 share, known through their destructors (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ARRAY01368C90_H
#define TLG_GAME_ARRAY01368C90_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_types.h"

/* derived names: one record of the array below, 0x48 bytes: an array of
 * names at +0x8 and an array of plain values at +0x20 (FUN_01368c90 gives
 * the second's block back first, then releases the names). The rest is not
 * traced. */
struct Record01368c90 /* derived name */
{
    u8 unknown0[0x8];
    Array05943280<Name> names8;   /* +0x8 */
    Array05943280<u32> unknown20; /* +0x20 */
    u8 unknown38[0x10];
};

/* derived names: an array of those records whose elements are destroyed
 * out of line (FUN_01368c90: first to last, the block and the count read
 * again at each one; six callers), the block given back in line after it
 * (0x136a274: `lea rdi, [r15+0x70]; call 0x1368c90; mov rax, [r15+0x70]`
 * and the release). The block at +0x0, the count at +0x8; the rest as the
 * game's array (tlg_game_array.h), not traced. */
class Array01368c90 /* derived name */
{
  public:
    ~Array01368c90()
    {
        FUN_01368c90();
        releaseBlock(data);
    }

    void FUN_01368c90(); /* derived name: every record destroyed */

  private:
    Record01368c90 *data; /* +0x0 */
    u32 count;            /* +0x8 */
    u32 capacity;         /* +0xc */
    u32 allocator;        /* +0x10 */
};

/* derived names: a member whose destructor is out of line (0x21e350, its
 * row named for it, D15; six callers): it empties itself (FUN_0021f190),
 * clears its count at +0x10, gives its block at +0x8 back through a
 * reallocation to no capacity (+0x14) and releases what is left. 0x60
 * bytes are its room in both classes; its fields are not traced here. */
class Object0021e350 /* derived name */
{
  public:
    ~Object0021e350();

  private:
    u8 unknown0[0x60];
};

#endif
