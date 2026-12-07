/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder009530f0.h"

/* derived name: a held session is closed and the reference emptied */
void FUN_009530f0(Holder009530f0 *self) /* derived name */
{
    if (Session009530f0 *session = self->session.get()) {
        session->close();
        self->session.clear();
    }
}
