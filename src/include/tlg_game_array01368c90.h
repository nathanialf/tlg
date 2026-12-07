/* src/include/tlg_game_array01368c90.h: two members the classes at
 * 0x16cb738 and 0x16cb788 share, known through their destructors (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ARRAY01368C90_H
#define TLG_GAME_ARRAY01368C90_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_math.h"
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

/* derived names: a cell of the grid below: the ids of what lies in it, an
 * array of 32-bit values (FUN_00220d00 reads the block at +0x0 and the
 * count at +0x8; the destructor gives the block back, FUN_0021f190) */
struct Cell0021f190 /* derived name */
{
    Array05943280<u32> ids; /* +0x0 */
};

/* derived names: a member whose destructor is out of line (0x21e350, its
 * row named for it, D15; six callers; leaf_0021e350.cpp): it empties
 * itself (FUN_0021f190), then empties its array at +0x8 and gives the block
 * back (clear(), then the array's destructor). 0x60 bytes are its room in
 * both classes. */
class Object0021e350 /* derived name */
{
  public:
    ~Object0021e350();

    /* derived name: the grid emptied (leaf_0021f190.cpp): each cell
     * destroyed and its block given back, then the grid's; with a heap at
     * +0x0 both go to the heap that owns them, else the cells are deleted
     * and the grid released */
    void FUN_0021f190();

  private:
    void *heap0; /* +0x0: the cells' heap, when they come from one (tested only) */
    /* +0x8: elements of 16 bytes aligned to 16 (the reallocation's
     * alignment, `mov ecx, 0x10` at 0x21e395); not traced */
    Array05943280<Float4A> unknown8;
    Cell0021f190 **cells; /* +0x20: size[0] * size[1] * size[2] of them */
    u8 unknown28[0x28];
    u32 size[3]; /* +0x50: the cells along x, y and z */
    u8 unknown5c[0x4];
};

/* derived name: the ids of the cells a box overlaps (its corners measured
 * from the grid's origin, cells of 0.2), each id added once
 * (leaf_00220d00.cpp; FUN_0021f8b0 and FUN_0021ffe0 pass the grid's size
 * and cells) */
void FUN_00220d00(Array05943280<u32> *ids, const u32 size[3], Cell0021f190 **cells, float x0,
                  float y0, float z0, float x1, float y1, float z1);

#endif
