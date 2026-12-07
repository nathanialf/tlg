/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00aabe40.h"

/* FUN_00ab2b50: the table's set of a name's value (derived name).
 * NONMATCHING: far from the base (round 609C): the base takes a new entry
 * from the free list after filling an empty list from a new block, tests it
 * for null after its names are cleared, and copies the value without a test;
 * this template assigns it (the operator's test), so its lock site is not
 * formed. Round 1080D: allocate() written as "an empty free list filled
 * from a new block (the list set to its first entry), then the head
 * taken" reproduces the base's block path here (53/144 from 20) but moves
 * FUN_004acf60 (setByHash, the two-path form in the base) away, so this
 * table is not NameTable's: a container of its own. Its callers
 * (FUN_00aace90 at +0x1160, FUN_00aaba60 at +0x120 of Links00aabe40) pass
 * the value's local without a copy and keep its index across the call: the
 * value is taken by const reference (`mov r13, rcx`, read through r13).
 * Round 1255C: set<const Name &> on the entry, now declared in
 * tlg_game_links00aabe40.h (the links' +0x1160 is this table): 20/144, the
 * same residual (the block path, the null test after the constructor's
 * stores, the value's copy without a test or a release). */
template void NameTable<Entry00ab2b50, 256>::set<const Name &>(const Name &name, unsigned hash,
                                                               const Name &value);
