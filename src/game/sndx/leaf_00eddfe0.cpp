/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: a callback FUN_00ee22d0 passes twice (lea at 0xee350f and
 * 0xee3d68) with a context on its stack, a float and a count (the count zeroed
 * before the call): counts the object when its float at +0x3e0 is not positive
 * or is above the context's value times its float at +0x3e8 plus its float at
 * +0x3e4, and returns 0. The callback's caller and the meaning of the return
 * value are not traced. */
int FUN_00eddfe0(Player00edd500 *player, void *data, u32) /* derived name */
{
    Waiting00eddfe0 *waiting = static_cast<Waiting00eddfe0 *>(data);
    const float limit = player->unknown3e0;
    if (limit <= 0.0f || limit > waiting->elapsed * player->unknown3e8 + player->unknown3e4)
        waiting->count++;
    return 0;
}
