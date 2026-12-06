/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_emitter013987a0.h"

void FUN_013993a0(const Emitter013987a0<Particle013987a0> *emitter);

/* derived name: the particles drawn anew by the emitter's mode */
void FUN_013987a0(const Emitter013987a0<Particle013987a0> *emitter)
{
    switch (emitter->mode) {
    case 0:
        drawEach013987a0(emitter, FUN_013989c0);
        break;
    case 1:
        drawEach013987a0(emitter, FUN_01398cb0);
        break;
    case 2:
        drawEach013987a0(emitter, FUN_01399060);
        break;
    case 3:
        FUN_013993a0(emitter);
        break;
    }
}
