/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_table00ca41c0.h"

/* derived name: the command "modifier" (the object at 0x17ac7c0, its
 * vtable 0x16d7610) added to the game's commands unless one of that name is
 * there (FUN_00c521e0 adds one) */
extern Command05938c40 D_17ac7c0;

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* the constructor (0xca74d0): empty, and the command "modifier" registered */
Table00ca41c0::Table00ca41c0()
{
    Object013b3a80 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!game->commands->find("modifier", &found))
        FUN_00c521e0(game->commands, "modifier", &D_17ac7c0);
}

Table00ca41c0::~Table00ca41c0()
{
    reset();
}
