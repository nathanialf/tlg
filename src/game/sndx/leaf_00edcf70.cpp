/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sndx_arena.h"
#include "tlg_sndx_node00ede520.h"

/* derived names: a player reset with every player under it: its parameters'
 * marks of change (+0xcc) and the groups' (+0xdc) cleared, their byte at
 * +0xe4 copied to +0xe5, each child reset in turn, then the byte at +0x2ad
 * cleared (the instance's reset, FUN_00ed6740, resets its players so) */
void FUN_00edcf70(Player00edd500 *player) /* derived name */
{
    sndxClear(player->parameters.changed, sizeof(player->parameters.changed));
    player->parameters.dirtyGroups = 0;
    player->parameters.unknown29 = player->parameters.unknown28;
    for (Player00edd500 *child = player->children.prev->player; child;
         child = child->link.prev->player)
        FUN_00edcf70(child);
    player->unknown2ad = 0;
}
