/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"

/* FUN_003e4440: the commands' append (tlg_game_command003e4440.h), the
 * array's push (tlg_game_array.h; the growth is the header's) inlined in a
 * member that takes the reference by value: the makers hand it a temporary
 * they destroy after the call, and with the member's body in another unit
 * the link carries the temporary's pointer over the call (the release reads
 * the count at the command, `cmp dword [r14+8], 0xdeadc0de` at 0x3e14c6).
 * The body is FUN_001b59d0's byte for byte.
 * Called from 13 sites in 13 functions (FUN_003e12d0 to FUN_003e38e0), each
 * forming the array's address at +0x450 of its object. */
void Commands003e4440::add(Ref00503fb0<Command003e4440> command)
{
    push(command);
}
