/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_emitter013987a0.h"

void FUN_0139a520(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */
void FUN_0139a760(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */
void FUN_0139a9a0(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */
void FUN_0139abe0(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */

/* derived name: the particles drawn anew by the emitter's mode, each draw
 * with a fifth point and a period (FUN_0139a520 and its copies) */
void FUN_0139a270(const Emitter013987a0<Draw013989c0> *emitter)
{
    switch (emitter->mode) {
    case 0:
        drawEach013987a0(emitter, FUN_0139a520);
        break;
    case 1:
        drawEach013987a0(emitter, FUN_0139a760);
        break;
    case 2:
        drawEach013987a0(emitter, FUN_0139a9a0);
        break;
    case 3:
        drawEach013987a0(emitter, FUN_0139abe0);
        break;
    }
}
