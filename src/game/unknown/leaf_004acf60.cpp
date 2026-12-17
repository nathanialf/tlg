/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_handlers004acf60.h"

/* FUN_004acf60: the handler of a name's hash set in a table of 16
 * buckets: the entry's when the hash is there, else an entry taken from
 * the free list (or a new block of them) with the hash, the name and the
 * handler, put at the head of its bucket and counted */
template void
NameTable<HandlerEntry004acf60, 16>::setByHash<Handler004acae0>(const Name &name, unsigned hash,
                                                                Handler004acae0 value);
