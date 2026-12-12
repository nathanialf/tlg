/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_handlers004acf60.h"

/* FUN_004acf60: the handler of a name's hash set in a table of 16
 * buckets: the entry's when the hash is there, else an entry taken from
 * the free list (or a new block of them) with the hash, the name and the
 * handler, put at the head of its bucket and counted */
// NONMATCHING: 393 bytes for 433, one compile: the search, the free-list path and the name's
// assignment are the base's; allocate()'s new block differs: the base counts the chain loop in 64
// bits (`dec rbx`, n - 1 in r8 for first[n - 1]) and keeps the address of the new entry's next
// (`lea rdi, [r14+0x10]` on the free path, `add rdi, 0x20` on the block's) for the bucket head's
// store at the end, where the build stores through [r14+0x10]. allocate() is shared with matched
// rows (set, add, findOrAdd), so its form is changed only with them re-checked. Round 1765E: the
// block is NameTable::addBlock() now (the 64-bit count and the last entry by the count, as the base):
// 394 bytes, not read again
template void
NameTable<HandlerEntry004acf60, 16>::setByHash<Handler004acae0>(const Name &name, unsigned hash,
                                                                Handler004acae0 value);
