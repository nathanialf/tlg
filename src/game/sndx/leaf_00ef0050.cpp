/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_instance.h"
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

/* derived names: a parameter of the player set by its kind's letter: 'B'
 * and 'C' a value of the track of the id's low byte, 'D' and 'E' one of the
 * node whose id is the id's low half (the index the id's high half for
 * both), 'P' and 'Q' by the id's third byte (2 a global variable by its
 * id, 4 one of the player's eight levels, 5 one of the 32 levels of the
 * object at 0x5a8e0a8, else a variable of the player's object in its
 * owner's scope), 'R' and 'S' the id's bit raised when the value is 0 */
void FUN_00ef0050(Player00ef0800 *player, int kind, u32 id, float value) /* derived name */
{
    switch (kind) {
    case 'B':
    case 'C':
        player->tracks[id & 0xff].values.write(id >> 16, value);
        break;
    case 'D':
    case 'E':
        for (Node00ef0050 *node = player->nodes.prev->node; node; node = node->link.prev->node) {
            if (node->id == (u16)id) {
                node->values.write(id >> 16, value);
                break;
            }
        }
        break;
    case 'P':
    case 'Q': {
        const u32 place = id & 0xff0000;
        const u32 index = id & 0xffff;
        switch (place) {
        case 0x50000:
            if (index < 32)
                D_5a8e0a8->levels[index] = value;
            break;
        case 0x20000:
            FUN_00f0a6f0(index, 0, 0, value);
            break;
        case 0x40000:
            if (index < 8)
                player->levels[index] = value;
            break;
        default:
            FUN_00f0a310(&player->owner->scope, player->object, index, 0, value);
            break;
        }
        break;
    }
    case 'R':
    case 'S': {
        const u32 word = id >> 5;
        const u32 bit = id & 31;
        player->silent[word] =
            (player->silent[word] & ~(1u << bit)) | ((u32)(value == 0.0f) << bit);
        break;
    }
    }
}
