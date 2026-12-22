/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b19c8.h"

/* derived name: the array at +0x10 emptied under its lock (0x9f57e9): each
 * element destroyed (0x1387dd0), the count cleared and the block given back
 * (the array's clear()) */
void FUN_009f57c0(Object016b19c8 *self)
{
    self->attached.lock.lock();
    self->attached.clear();
    self->attached.lock.unlock();
}

/* derived names: the complete destructor: FUN_009f57c0 first, then the
 * record at +0x28 and the array at +0x10 destroyed (each element through
 * 0x1387dd0, then the block given back). FUN_009f5960, slot 1, is the
 * deleting one; the base holds this body inlined in it where the build calls
 * it (three storers of the vtable: the inline-cost margin, not claimed). The
 * destructor is the class's key function, so this file emits the vtable. */
Object016b19c8::~Object016b19c8()
{
    FUN_009f57c0(this);
}
