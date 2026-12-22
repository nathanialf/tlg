/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00a18f00.h"

/* FUN_00a18f00: the value of a key set in one of the save records' tables
 * of names by name: the entry's when the hash and the key are there (the
 * value assigned when it differs), else an entry taken from the free list
 * (or a new block of them) with the hash, the key and a copy of the value,
 * put at the head of its bucket and counted */
// NONMATCHING: 489 bytes for 489 in the whole module (round 2122S, read only), one divergence left, registers:
// the base copies the hash to r15d and masks the bucket in place (`mov r15d, edx; and edx, 0x3f` at 0xa18f17,
// the bucket in rdx to the end, so the release's exchange in edi), the build masks a copy of r15d in r8.
// Everything else, addBlock()'s loop included, is the base's
// Round 2124S: a 64-bit hash whose low half is kept is refuted (2 compiles): the whole parameter goes to r15
template void NameTable<Entry00a18f00, 64>::setCopy<const Name &>(const Name &name, unsigned hash,
                                                                  const Name &value);
