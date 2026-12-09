/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_node.h"
#include "tlg_types.h"

/* derived name: sets a state on a node and on its tree, the children after
 * the node (called from FUN_00ede020 and FUN_00ee5950); the third argument
 * is handed down unread. Returns 0. */
// NONMATCHING: the chain on the state: the base keeps it a chain in source order (state 3's
// own arm with the shift unfolded, `shl edx, cl`, then 2, then 1, the byte read once above them);
// the build makes a switch of 1 and 2 (lowered 1 first) and joins state 3 to the default arm
// (the switch formation of round 388D's notes; with state 3 its own arm all four become one switch)
// Tried (672C): the 1 arm first: the switch compares 2 then 1 as the base (168 bytes, 28/54), state 3 still
// joined to the default; the byte read once into a local: state 3 threaded but folded (`or 8`), 152 bytes.
// Round 1699E, one diagnostic: the three arms as a function of a throwaway second unit of a mini
// (inlined by the link): 184 bytes, 9/57, state 3's arm folded (`or byte [rdi + 0xe4], 8`). Not the
// base. Reading: the base's state-3 path holds its own UNFOLDED copy of the last arm (`shl edx, cl`
// with cl 3, 0xedd76d): the copy was made after the last pass that knows the state is 3 there
// (GVN), so by a late JumpThreading; every form that lets an earlier one thread it folds the shift.
int FUN_00edd740(SndxNode00edd740 *node, const int *state, int unknown)
{
    const int s = *state;
    if (s == 3 && (node->flags & 1))
        return 0;
    if (s == 1)
        node->states = (node->states & ~6) | 2;
    else if (s == 2)
        node->states = (node->states & ~6) | 4;
    else
        node->states |= 1 << s;
    if (s == 3 && (node->flags & 2))
        return 0;
    for (SndxNode00edd740 *child = node->children->next; child; child = child->sibling->next)
        FUN_00edd740(child, state, unknown);
    return 0;
}

/* derived name: a volume handed down a node's tree: a node whose resource is
 * being unregistered takes state 6 first; the node's kind is told when it
 * has a place for it (the volume is still in its register at the call: that
 * the callee reads it is not shown by this function); each child gets the
 * volume, scaled by the node's own when its bit 21 is set, the next child
 * read before the child is visited */
void FUN_00ede020(SndxNode00edd740 *node, float volume) /* derived name */
{
    const Object00efb0a0 *object = node->object;
    if (object && (entryUnregistering(object->handle) || entryUnregistering(object->unknown0))) {
        SndxStateChange00ede020 change;
        change.state = 6;
        FUN_00edd740(node, &change.state, 0);
    }
    if (node->ops->volumeSet)
        node->ops->volumeSet(node, volume);
    SndxNode00edd740 *child = node->children->next;
    if (!child)
        return;
    const float childVolume = ((node->unknownbc & 0x200000) ? node->childVolume : 1.0f) * volume;
    while (child) {
        SndxNode00edd740 *next = child->sibling->next;
        FUN_00ede020(child, childVolume);
        child = next;
    }
}
