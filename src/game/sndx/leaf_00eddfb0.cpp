/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: a callback (its address taken twice by FUN_00ee22d0):
 * calls the function pointer at +0x38 of the record at +0x90, when set, with
 * the object and the two ints its argument points to; returns 0. The types
 * are not traced. */
int FUN_00eddfb0(Player00edd500 *player, void *data, u32) /* derived name */
{
    const Words00eddfb0 *words = static_cast<const Words00eddfb0 *>(data);
    if (player->ops->unknown38)
        player->ops->unknown38(player, words->first, words->second);
    return 0;
}
