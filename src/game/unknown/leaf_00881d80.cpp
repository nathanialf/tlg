/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016af2d8.h"

/* derived name: the game menu's links (+0x1e8, made by slot 8) taken out,
 * last first, and the reference emptied; nothing is done when there are
 * none. Called by slot 8 before it makes them anew and by slot 9
 * (FUN_00881c80). */
void FUN_00881d80(Object016af2d8 *menu) /* derived name */
{
    if (menu->held1e8.get()) {
        unlinkAll(menu->held1e8);
        menu->held1e8.clear();
    }
}
