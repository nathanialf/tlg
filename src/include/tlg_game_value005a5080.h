/* src/include/tlg_game_value005a5080.h: what FUN_005a5080 keeps from call to call and
 * hands to FUN_005a5480, the call it queues. Every name here is derived. */
#ifndef TLG_GAME_VALUE005A5080_H
#define TLG_GAME_VALUE005A5080_H

#include "tlg_game_node.h"
#include "tlg_game_bhvnode.h"

struct CallArguments583950; /* tlg_device_thunk.h */

/* derived names: what the node keeps in the owner's list: the association of
 * the clip played last and the one before it, the time since it changed and
 * how far that is of the time a change takes, 0 to 1 */
struct Value005a5080 { /* derived name */
    AtomicRef0045c470<AnimationAssociationData> previous;
    AtomicRef0045c470<AnimationAssociationData> current; /* +0x8 */
    float time;                                          /* +0x10 */
    float duration;                                      /* +0x14 */
    float weight;                                        /* +0x18 */
};

int FUN_005a5480(void *vm, const CallArguments583950 *arguments); /* derived name */

#endif
