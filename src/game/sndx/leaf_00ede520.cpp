/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_node00ede520.h"

void FUN_00ede520(Node00ede520 *node, bool flag, float value) /* derived name */
{
    u8 forced = flag;
    if ((node->unknownDC | node->unknown248) != 0) {
        forced = 1;
    }
    if (node->unknown2AD != 0) {
        forced = 1;
    }
    if (node->methods->unknown58 != 0) {
        node->methods->unknown58(node, forced, value);
    }
    Node00ede520 *child = node->children->first;
    while (child != 0) {
        Node00ede520 *next = child->link->next;
        FUN_00ede520(child, forced, value);
        child = next;
    }
}
