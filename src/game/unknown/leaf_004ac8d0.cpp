/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_target004ad600.h"

/* derived names: slot 8 of the vtable at 0x16a9fe8: the target's counted
 * reference given up (FUN_004ab640), the two arrays emptied as
 * "Marker.clearlaunch.enter" does (FUN_004ad6b0: the pointers at +0x1d0
 * cleared, the objects at +0x1b8 deleted), then, when the flag at +0x1e8 is
 * set, the manager's count at +0xc4 lowered (and FUN_004aebc0 called) if
 * it is not zero, and the flag cleared */
void FUN_004ac8d0(Target004ad600 *self) /* derived name */
{
    FUN_004ab640(self);
    int count = self->unknown1d0.size();
    for (int i = 0; i < count; i++)
        self->unknown1d0[i] = 0;
    self->unknown1d0.removeAll();
    count = self->unknown1b8.size();
    for (int i = 0; i < count; i++) {
        delete self->unknown1b8[i];
        self->unknown1b8[i] = 0;
    }
    self->unknown1b8.removeAll();
    if (self->unknown1e8) {
        Manager004ae010 *manager = D_57c9390->unknown38->unknown900->unknown88;
        if (manager->unknownC4) {
            --manager->unknownC4;
            FUN_004aebc0(manager);
        }
        self->unknown1e8 = false;
    }
}
