/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00ced570.h"
#include "tlg_game_objectlist.h"

/* FUN_013b0db0: the list of Object00ced570 (tlg_game_objectlist.h) has its
 * add as a function of its own in the executable: the member instantiated
 * here. Called once (0xce271d, FUN_00ce2500, for the lists at +0x30, +0xa0,
 * +0xd8 and +0x260 of its holder); the list at +0x68 has the body inline
 * there (0xce2563 to 0xce2661). */
// NONMATCHING: 81/92, 332 bytes against 334 (round 1832D, 3 compiles): every instruction's form is the
// base's (the barrier, the link, the head as the link less 0x38); left: register assignment, the
// object's spill (`mov [rbp-0x88], rsi`) at the join block's start in the base, after `mov r12d, 1;
// xor eax, eax` here, and the lock's address in r13 with the queue in r14 (here r14 / r13). Not the
// link named before the lock (no change). The same class in FUN_00d62c90 (97/105) and the siblings.
template void ObjectList00ce2900<Object00ced570>::add(Object00ced570 *);
