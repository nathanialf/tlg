/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013bb780.h"

/* derived names: the complete destructor of the global objects at 0x5989e88
 * and 0x5989ea0 (tlg_game_object013bb780.h), registered with __cxa_atexit by
 * FUN_00d701d0 (func_00d701d0.cpp); its own body is empty, so the
 * destructor of its first member, the array's (0x134f620, which releases
 * the references in the block at +0x0 counted by the int at +0x8), runs as
 * a tail call. */
Object013bb780::~Object013bb780() {}

int Object013bb780::indexOf(const Ref00503fb0<Object016b9108> &value) const
{
    for (unsigned i = 0; i < count; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
