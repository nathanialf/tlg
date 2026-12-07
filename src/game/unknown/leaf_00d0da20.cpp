/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_triple00d0da20.h"

/* FUN_00d0da20: the append (the count raised, the block grown when it is
 * full, then the element's copy). It is add(), the index it returns
 * dropped by the link: FUN_013b4990 calls it for an append and an insert at
 * the count (`jmp 0xd0da20`) and appends inline through push() where the
 * value is first searched for, as FUN_013493e0 does over Names with add's
 * FUN_01344a20; no caller reads the index, and the link's
 * DeadArgumentElimination removes the return of an instantiation it has
 * made local (the module equals the base's 193 bytes; this file alone
 * keeps the `mov eax, r15d`) */
template unsigned Array05943280<Triple00d0da20>::add(const Triple00d0da20 &);
