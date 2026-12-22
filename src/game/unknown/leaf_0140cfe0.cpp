/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_state0140cfe0.h"

/* derived names: steps the state by an input (0 and 5 stop it, 1 starts
 * it, 3 starts it unless running, 4 starts it when off, others keep it);
 * while the owner's control is clear in mode 1 it is running when the
 * owner's entry is active, else started. Off, it has not fired; started,
 * it fires and copies the source; running, it fires once its time passes 1
 * (three a step). FUN_010c79e0 calls it three times; FUN_01491520 is its
 * bytes. */
void FUN_0140cfe0(State0140cfe0 *self, int input, const Source0140cfe0 *source) /* derived name */
{
    if (!self->enabled)
        self->state = 0;
    else if (self->track->owner->control->unknown1c == 0 && self->track->owner->control->mode == 1)
        self->state = self->track->owner->entries[self->index].active ? 2 : 1;
    else {
        switch (input) {
        case 0:
        case 5:
            self->state = 0;
            break;
        case 1:
            self->state = 1;
            break;
        case 3:
            if (self->state != 2)
                self->state = 1;
            break;
        case 4:
            if (self->state == 0)
                self->state = 1;
            break;
        }
    }
    const int state = self->state;
    int &fired = self->fired;
    if (state != 0) {
        int now = fired;
        if (state == 1)
            now = 1;
        if (state == 2 && !now) {
            self->time += self->track->control->step * 3.0f;
            if (self->time > 1.0f) {
                self->time -= 1.0f;
                now = 1;
            }
        } else {
            self->time = 0.0f;
        }
        fired = now;
        if (state == 1) {
            const Source0140cfe0 start = *source;
            self->unknown58 = start.unknown4;
            self->unknown60 = start.unknownc;
            self->unknown64 = start.unknown10;
            self->unknown54 = self->unknown2c;
            self->unknown5c = 0;
        }
    } else {
        fired = 0;
    }
}
