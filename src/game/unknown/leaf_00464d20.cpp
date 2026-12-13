/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: makes an array of Names a copy of another under the
 * other's lock, the body of FUN_004bb5f0 (leaf_004bb5f0.cpp) in another
 * unit: the same instructions and callees, its own copy of the stack
 * guard's and the thread pointer's references. Called twice from
 * FUN_004315b0 (0x431a68, 0x431a7c) and from FUN_004691e0 (0x469317). */
void FUN_00464d20(Array01343a80<Name> *names, Array01343a80<Name> *other) /* derived name */
{
    other->lock.lock();
    *names = *other;
    other->lock.unlock();
}
