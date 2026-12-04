/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_013455b0: the int at +0x34 and the float at +0x30 (the first reset's last store, the second's first) are merged into one 8-byte store where the base keeps two dword stores. */
#include "tlg_game_part0134af20.h"

/* FUN_013455b0: the constructor: the base's (its reference null, then its
 * reset), then the class's own reset (tlg_game_part0134af20.h) */
Member013455b0::Member013455b0()
{
    reset();
}
