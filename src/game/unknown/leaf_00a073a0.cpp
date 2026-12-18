/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00a073a0.h"

Object00a073a0::~Object00a073a0()
{
    FUN_00a073e0();
}

/* derived name: under the lock of the array at +0x10, its references
 * dropped and its block given back (the layer's clear(), FUN_00a07710,
 * called at 0xa074d3) */
void Object00a073a0::FUN_00a073e0()
{
    unknown10.lock.lock();
    unknown10.clear();
    unknown10.lock.unlock();
}
