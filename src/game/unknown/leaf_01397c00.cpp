/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_emitter013987a0.h"

void FUN_0139a520(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */
void FUN_0139a760(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */
void FUN_0139a9a0(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */
void FUN_0139abe0(const Ranges013989c0 *ranges, Draw013989c0 *draw); /* derived name */

// NONMATCHING: 695 bytes against 675 after 1 compile: the emitter's fields are read relative to the
// part (`[rdi - 0x20]`, the part's pointer kept and spilled beside the emitter's), where the base
// reads them from the emitter's pointer alone (`add r13, -0x40` once); the rest is FUN_0139a270's.
/* derived name: FUN_0139a270 reached from the emitter's part at +0x40 */
void FUN_01397c00(const Part013987a0 &part)
{
    const Emitter013987a0<Draw013989c0> &emitter =
        static_cast<const Emitter013987a0<Draw013989c0> &>(part);
    switch (emitter.mode) {
    case 0:
        drawEach013987a0(&emitter, FUN_0139a520);
        break;
    case 1:
        drawEach013987a0(&emitter, FUN_0139a760);
        break;
    case 2:
        drawEach013987a0(&emitter, FUN_0139a9a0);
        break;
    case 3:
        drawEach013987a0(&emitter, FUN_0139abe0);
        break;
    }
}
