/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_004066c0: the five Name pairs at +0x78: the base keeps their destroy loop rolled (`add rbx, -8`, `cmp rbx, -0x28`), the build unrolls it, as FUN_002e2aa0's five members (leaf_002e2aa0.cpp). */
#include "tlg_game_object016a97c8.h"

/* derived name: FUN_004066c0, the key function (FUN_00407090 the deleting
 * one): an empty body; the members are released last first, then the
 * base's */
Object016a97c8::~Object016a97c8() {}
