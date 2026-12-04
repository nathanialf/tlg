/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_002e2aa0: the five members at +0xa0 (0xb0 bytes, a reference at +0x98): the base keeps their destroy loop rolled (`lea r12, [rax-0xb0]`, `cmp r12, r15`), the build unrolls it; the rest is equal in order (cookbook 2000: the loop or the unroll is the compiler's choice by N; four unroll in the base, here five do not). */
#include "tlg_game_object016a8228.h"

/* derived name: FUN_002e2aa0, the key function (FUN_002e30e0 the deleting
 * one): an empty body; the members are released last first (the third
 * array's block, the reference at +0x410, the five members' references in
 * a loop, the two arrays of references by FUN_0134f620, the eight
 * references), then the base's */
Object016a8228::~Object016a8228() {}
