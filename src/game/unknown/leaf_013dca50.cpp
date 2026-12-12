/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d6840.h"

/* derived name: slot 2 of Object016d4348 (called by FUN_013dc9a0 for the
 * member at +0x30 of Object016d4b78): the object's own values made 368
 * zeros, then each of its ten parts reset (Object013d6840::reset, in line:
 * 72 zeros each). The base holds the parts' bodies and no call through
 * their vtables, so the call is bound to the part's class by name (cookbook
 * 146); ten named members called directly would give the same bytes. */
void Object016d4348::reset()
{
    values18.resize(368);
    for (unsigned i = 0; i < values18.size(); ++i)
        values18[i] = 0;
    for (int i = 0; i < 10; ++i)
        parts[i].Object013d6840::reset();
}
