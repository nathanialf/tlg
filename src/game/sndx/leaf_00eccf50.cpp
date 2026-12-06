/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: a node of a tree of eight children, counted at +0x4c */
struct Node00eccf50 { /* derived name */
    u8 unknown0[0x4c];
    s32 references;            /* +0x4c */
    Node00eccf50 *children[8]; /* +0x50 */
};

/* derived name: one reference more on every node below a node, and on the
 * node itself when `self` is set (the children are always counted) */
void FUN_00eccf50(Node00eccf50 *node, int self) /* derived name */
{
    /* volatile: the count other threads change, as read (the frame slots at
     * rbp-0x24 and rbp-0x28, as tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    for (int i = 0; i < 8; ++i) {
        if (node->children[i])
            FUN_00eccf50(node->children[i], 1);
    }
    if (self) {
        do {
            current = node->references;
            next = current + 1;
        } while (sndxCompareAndSwap(&node->references, current, next) != current);
    }
}
