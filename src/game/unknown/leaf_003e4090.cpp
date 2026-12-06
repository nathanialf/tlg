/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_simd.h"

/* derived names: FUN_003e4090 appends a copy of an array of 16-byte vectors
 * to an array of such arrays (tlg_game_array.h's push, the 0x18-byte
 * elements grown with alignment 8): the copy is Array01343a80's, its lock
 * made free (`mov dword [..+0x14], 0`), the block asked for with alignment
 * 16 and the vectors copied in one memcpy (the tail jump). Called from 3
 * sites in FUN_0041c7c0, each after FUN_003e4f00 filled the local array;
 * what the vectors hold is not traced. */
// NONMATCHING: in a module probe with leaf_0139e0d0.cpp (currentHeapIndex in line) one class
// is left: the copy's block lookup is the base's tagged form (`movzx edx, byte [rsi-0x10];
// xor edi, edi; cmp edx, 0xa; jne`), the reallocateOwnedBlock split (tlg_game_block.h)
template void Array05943280<Array01343a80<Vec4>>::push(const Array01343a80<Vec4> &);
