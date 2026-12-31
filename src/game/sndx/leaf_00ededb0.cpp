/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived name: a question put to a player's kind (its address taken by FUN_00ee5d20, 0xee6177);
 * 0 where the kind takes none */
int FUN_00ededb0(Player00edd500 *player, void *data, u32 flags) /* derived name */
{
    const Question00ededb0 *question = static_cast<const Question00ededb0 *>(data);
    if (player->ops->ask)
        return player->ops->ask(player, question->asker, 0, question->question, question->data);
    return 0;
}
