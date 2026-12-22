/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00a18f00.h"

/* FUN_00a18f00: the value of a key set in one of the save records' tables
 * of names by name: the entry's when the hash and the key are there (the
 * value assigned when it differs), else an entry taken from the free list
 * (or a new block of them) with the hash, the key and a copy of the value,
 * put at the head of its bucket and counted */
// NONMATCHING: single-unit and with its two written callers, 489 bytes for 489, every instruction in its place
// (round 2154B, the present addBlock()). Left, registers: the bucket in rdx and the new name's exchange in edi in
// the base (0xa18f17, 0xa1902a), here the bucket in r8 and the exchange in edx. Greedy's trace: the bucket's
// piece is given r8 and looks for a cheaper register, and the exchange's -1 in edx is not spillable (its range
// has no instruction inside it); in the base it is evicted. Tried: the hash as 64 bits (one 64-bit copy of it)
template void NameTable<Entry00a18f00, 64>::setCopy<const Name &>(const Name &name, unsigned hash,
                                                                  const Name &value);
