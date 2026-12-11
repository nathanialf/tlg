/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived name: sets a state on a player and on its tree, the children
 * after the player (called from FUN_00ede020 and FUN_00ee5950); the third
 * argument is handed down unread. Returns 0. */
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
int FUN_00edd740(Player00edd500 *player, const int *state, int unknown)
{
    const int s = *state;
    if (s == 3 && (player->flags & 1))
        return 0;
    if (s == 1)
        player->parameters.unknown28 = (player->parameters.unknown28 & ~6) | 2;
    else if (s == 2)
        player->parameters.unknown28 = (player->parameters.unknown28 & ~6) | 4;
    else
        player->parameters.unknown28 |= 1 << s;
    if (s == 3 && (player->flags & 2))
        return 0;
    for (Player00edd500 *child = player->children.prev->player; child;
         child = child->link.prev->player)
        FUN_00edd740(child, state, unknown);
    return 0;
}

/* derived name: a rate handed down a player's tree: a player whose resource
 * is being unregistered takes state 6 first; the player's kind is told when
 * it has a place for it (the rate is still in its register at the call: that
 * the callee reads it is not shown by this function); each child gets the
 * rate, scaled by the player's own (parameter 21) when that is set, the next
 * child read before the child is visited */
void FUN_00ede020(Player00edd500 *player, float rate) /* derived name */
{
    const Object00efb0a0 *object = player->object;
    if (object && (entryUnregistering(object->handle) || entryUnregistering(object->unknown0))) {
        SndxStateChange00ede020 change;
        change.state = 6;
        FUN_00edd740(player, &change.state, 0);
    }
    if (player->ops->rateSet)
        player->ops->rateSet(player, rate);
    Player00edd500 *child = player->children.prev->player;
    if (!child)
        return;
    const float childRate =
        (player->parameters.isSet(21) ? player->parameters.unknown7c : 1.0f) * rate;
    while (child) {
        Player00edd500 *next = child->link.prev->player;
        FUN_00ede020(child, childRate);
        child = next;
    }
}
