/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d35e0.h"

/* derived name: the complete destructor, its body empty: Object016ba190's
 * runs as a tail call. FUN_00c254f0 is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
// NONMATCHING: the base keeps the vptr store before the tail call (`lea
// rax, [0x16b8400]; mov [rdi], rax; jmp 0xd237d0`); the empty body skips it
// (the parked vptr-only class, docs/NOTES.md).
Object00c254e0::~Object00c254e0() {}
