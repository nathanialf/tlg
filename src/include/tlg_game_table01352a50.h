/* src/include/tlg_game_table01352a50.h: the entries of the tables of
 * counted node references keyed by name (game region; docs/TARGETS.md).
 * Every name here is derived. The tables are NameTable's
 * (tlg_game_nametable.h): of 64 buckets (cleared by FUN_01352a50), 32
 * (FUN_013aca00: Table00ca41c0's, tlg_game_table00ca41c0.h) and 1,024
 * (FUN_0135fae0). */
#ifndef TLG_GAME_TABLE01352A50_H
#define TLG_GAME_TABLE01352A50_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"

/* one entry, 0x18 bytes: the key's hash at +0x0 (its low bits pick the
 * bucket: `and eax, 0x1f` at 0x72d142), the name at +0x4, the reference at
 * +0x8 (put in by exchange: 0x900941 in Table00ca41c0's add), the next
 * entry of the bucket (or of the free list) at +0x10. */
struct TableEntry01352a50 {                  /* derived name */
    u32 hash;                                /* +0x0 */
    Name name;                               /* +0x4 */
    AtomicRef0045c470<Object016b9108> value; /* +0x8 */
    TableEntry01352a50 *next;                /* +0x10 */
};

/* the emptying of a table is compiled once for each size and called by its
 * users: 32 buckets by the destructor in leaf_00ca7660.cpp (0xca7684,
 * 0xca7717) and at 0xc38eb8, 1,024 by GameCamera's destructor (0x6350f3),
 * FUN_00635fb0 (a tail jump at 0x6364d6) and at 0x640c69 */
extern template void NameTable<TableEntry01352a50, 32>::clear();
extern template void NameTable<TableEntry01352a50, 1024>::clear();

/* an entry taken out by its name's index and its hash: compiled once (leaf_0072d130.cpp) and called by
 * FUN_0072c040 (0x72c781, 0x72c865, 0x72c95e) */
extern template void NameTable<TableEntry01352a50, 32>::remove(unsigned, unsigned);

#endif
