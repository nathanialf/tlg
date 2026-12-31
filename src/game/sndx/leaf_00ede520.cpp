/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_node00ede520.h"

void FUN_00ede520(Player00edd500 *player, bool flag, float value) /* derived name */
{
    u8 forced = flag;
    if ((player->parameters.dirtyGroups | player->slotsSet) != 0) {
        forced = 1;
    }
    if (player->unknown2ad != 0) {
        forced = 1;
    }
    if (player->ops->unknown58 != 0) {
        player->ops->unknown58(player, forced, value);
    }
    Player00edd500 *child = player->children.prev->player;
    while (child != 0) {
        Player00edd500 *next = child->link.prev->player;
        FUN_00ede520(child, forced, value);
        child = next;
    }
}
