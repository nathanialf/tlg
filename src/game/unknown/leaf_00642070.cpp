/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cameraparams00642070.h"

/* FUN_00642070: the reference of a camera parameter set by its name: the
 * entry's when the hash and the name are there, else an entry taken from the
 * free list (or a new block of them) with the hash, the name and a copy of
 * the reference, put at the head of its bucket and counted */
// NONMATCHING: single-unit, 79/168, 606 bytes for 606 (round 1765E, one compile after NameTable::take() and
// addBlock(): the allocation's join, its one construction and `test r15, r15` are the base's now). Left,
// registers: the base keeps the table in rdi to the allocation (`mov r15, rdi` before malloc) and the name
// in r13, the build moves the table to r14 at entry; and in the chain loop the base's old offset is a copy
// of the running one before a three-address add (`mov edx, ecx; lea ecx, [r14+rcx]` at 0x642120), the
// build's a zero extension before `add eax, r14d` (FUN_00a18f00's pair, leaf_00a18f00.cpp)
template void
CameraParams00642070::setCopy<Ref00503fb0<Object016b9108>>(const Name &name, unsigned hash,
                                                           Ref00503fb0<Object016b9108> value);
