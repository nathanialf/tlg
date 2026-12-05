/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00b32f80.h"

void Object01393730::slot0(Target01393730 *target, void *, unsigned short *entries)
{
    for (int i = 0; i < target->count; i++)
        entries[i] = 1;
    if (unknown8) {
        target->unknown58 = unknown8->unknown28;
        target->unknown60 = unknown8->unknown1828;
        target->unknown78 = unknown8->unknown1c28;
        target->unknown70 = unknown8->unknown1d28;
        target->unknown68 = unknown8->unknown1e28;
        target->unknown80 = unknown8->unknown2028;
        target->unknown88 = unknown8->unknown2428;
    }
}

Object01393730::~Object01393730()
{
    unknown8 = 0;
}
