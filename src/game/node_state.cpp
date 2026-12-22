/* src/game/node_state.cpp: the state byte of a node of the owner's list. It has
 * no address of its own in the base: the link inlines it at FUN_0059a680
 * (0x59a68d to 0x59a700), where each way without a state has its own zero and
 * the byte is widened after they join (`movzx eax, al; cmp eax, 1` at
 * 0x59a709): a call stood there when the caller's own unit was compiled. */
#include "tlg_device_thunk.h"

u8 Owner583950::stateOf(void *node) /* derived name */
{
    const u8 *state = selectState(node);
    return state ? *state : 0;
}
