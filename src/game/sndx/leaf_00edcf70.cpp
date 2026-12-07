/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_memory.h"
#include "tlg_sndx_node00ede520.h"

/* derived names: a node of the sound runtime reset with every node under
 * it: its 16 bytes at +0xcc and the int at +0xdc cleared, the byte at +0xe4
 * copied to +0xe5, each child (the first through the list at +0x48, the
 * next through the child's own link at +0x18, each one's +0x10) reset in
 * turn, then the byte at +0x2ad cleared (the instance's reset, FUN_00ed6740,
 * resets its nodes so). The structures are not traced further. */
void FUN_00edcf70(Node00ede520 *node) /* derived name */
{
    clearMemory(node->unknownCC, sizeof(node->unknownCC));
    node->unknownDC = 0;
    node->unknownE5 = node->unknownE4;
    for (Node00ede520 *child = node->children->first; child; child = child->link->next)
        FUN_00edcf70(child);
    node->unknown2AD = 0;
}
