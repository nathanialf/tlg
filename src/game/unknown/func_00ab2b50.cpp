/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00aabe40.h"

/* FUN_00ab2b50: the set of a table of links (derived name): the link of a
 * name found has its name to link to assigned, a new one is made with a copy
 * of it; the value taken by const reference (`mov r13, rcx`, read through
 * r13). */
// NONMATCHING: 489 bytes for 489, 117/128 (round 2170S): registers only, the bucket's index in r8 where the base has
// rdx (`movzx edx, r15b` at 0xab2b6a)
template void NameTable<Link00aabe40, 256>::setCopy<const Name &>(const Name &name, unsigned hash,
                                                                  const Name &value);
