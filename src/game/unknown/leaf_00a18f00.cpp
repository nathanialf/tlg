/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00a18f00.h"

/* FUN_00a18f00: the value of a key set in one of the save records' tables
 * of names by name: the entry's when the hash and the key are there (the
 * value assigned when it differs), else an entry taken from the free list
 * (or a new block of them) with the hash, the key and a copy of the value,
 * put at the head of its bucket and counted */
// NONMATCHING: single-unit, 487 bytes for 489 (round 1765E, five compiles), every block the base's
// (the search, the found entry's assignment, take()'s join with the one construction and its test,
// addBlock()'s chain loop with the 64-bit count). Left, registers: the base copies the hash to r15d
// and masks the bucket in place (`mov r15d, edx; and edx, 0x3f`, the bucket in rdx to the end, so
// the release's exchange in edi), the build masks a copy of r15d in r8; and in the chain loop the
// base's old offset is a copy of the running one before a three-address add (`mov edx, ecx; lea
// ecx, [r13+rcx]`, the last entry's index in eax), the build's a zero extension before `add eax,
// r13d` (the index in ecx): the same pair at FUN_00642070's loop (0x642120)
// Round 1830D (three compiles, header taken back): addBlock()'s loop with the next offset computed
// first (`unsigned next = offset + size; ((E *)(bytes + offset))->next = (E *)(bytes + next); offset
// = next;`) gives the base's loop registers and its `mov edx, ecx; lea ecx, ...` (488 bytes), left
// the lea's operand order (base `lea ecx, [r13+rcx]` 5 bytes, build `[rcx+r13]` 4: the add's
// operands; `size + offset` is canonicalised back; pool.entrySize read in the loop moves the two
// loads) and the bucket's register above, unchanged by it
template void NameTable<Entry00a18f00, 64>::setCopy<const Name &>(const Name &name, unsigned hash,
                                                                  const Name &value);
