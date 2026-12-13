/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ba158.h"

/* derived name: the creator of Object016ba158 (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 65/99 single and in its mini (1 compile): the store groups.
// The base stores +0x50 (8) first, the table's buckets (three 32-byte
// stores), +0x28 (16), +0x38 (8), the bucket count 8 and the entry size 0x18
// as two dwords (0xd1f750, 0xd1f75a: not merged, as at 0xae64c1), the count,
// +0x58 (8), +0x60 (4), +0xc8 (16), +0xd8 (8) and +0x40 (16) last
// (0xd1f71f to 0xd1f790); here +0x28 to +0x63 two overlapping 32-byte stores
// and the count / size one quadword. Lead: the zero runs the base lowers as
// separate memsets (MemCpyOpt) and the pool's two dwords never merged (another
// type or a store between them in the chain).
Object016b9108 *FUN_00d1f600(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ba158));
    D_59458a4.lock();
    D_59458a8 = D_5948178;
    return new (memory) Object016ba158(name);
}
