/* src/game/sndx/leaf_00d5c810.cpp: a sound emitter let go of (game region; docs/TARGETS.md). In
 * this directory with its destructor, leaf_00d5c340.cpp. */
#include "tlg_game_object016ba7f8.h"
#include "tlg_types.h"

/* derived name: what an emitter holds given up, ahead of its destructor (leaf_00d5c340.cpp) and by
 * FUN_00d636f0: the block of points with its count (0xd5c82d), the named values of the array and the
 * three beside it, the listener, the sound, then the manager's entry told so (the 1 at 0xd5cc4d) */
void FUN_00d5c810(Object016ba7f8 *self)
{
    if (self->unknown130) {
        delete[] self->unknown130;
        self->unknown12c = 0;
        self->unknown130 = 0;
    }
    self->arrayA0.clear();
    self->heldB8.clear();
    self->heldC0.clear();
    self->heldC8.clear();
    self->SoundListenerExt.clear();
    self->Sound.clear();
    if (self->unknown48) {
        self->unknown48->unknown8 = 1;
        self->unknown48 = 0;
    }
}
