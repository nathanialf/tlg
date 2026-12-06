/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_sndx_block05a8e0d8.h"

/* derived names: a node of the runtime's tree: its state bits at +0xe4 (bit
 * 1 or 2 one of two exclusive states, the others one bit per state), its
 * flags at +0xb8 (bit 0: state 3 is not taken, bit 1: state 3 stops at it)
 * and the list of its children (the link at +0x48 holds the first, each
 * child's link at +0x18 the next one). The other fields are not traced. */
struct SndxNode00edd740;

struct SndxLink00edd740 { /* derived name */
    u8 unknown0[0x10];
    SndxNode00edd740 *next; /* +0x10 */
};

/* derived name: what a kind of node does (the record at +0x90); the other
 * places are other units' (leaf_00ede520.cpp, leaf_00eddfb0.cpp) */
struct SndxNodeOps00edd740 { /* derived name */
    u8 unknown0[0x50];
    void (*volumeSet)(SndxNode00edd740 *node, float volume); /* +0x50 */
};

struct SndxNode00edd740 { /* derived name */
    u8 unknown0[0x18];
    SndxLink00edd740 *sibling; /* +0x18 */
    u8 unknown20[0x28];
    SndxLink00edd740 *children; /* +0x48 */
    u8 unknown50[0x40];
    const SndxNodeOps00edd740 *ops; /* +0x90 */
    u8 unknown98[0x8];
    const Object00efb0a0 *object; /* +0xa0: the object of the resource it plays */
    u8 unknowna8[0x10];
    u32 flags;     /* +0xb8 */
    u32 unknownbc; /* +0xbc: bit 21, the node scales its children's volume */
    u8 unknownc0[0x24];
    u8 states; /* +0xe4 */
    u8 unknowne5[0x53];
    float childVolume; /* +0x138 */
};

/* derived name: sets a state on a node and on its tree, the children after
 * the node (called from FUN_00ede020 and FUN_00ee5950); the third argument
 * is handed down unread. Returns 0. */
// NONMATCHING: the chain on the state: the base keeps it a chain in source order (state 3's
// own arm with the shift unfolded, `shl edx, cl`, then 2, then 1, the byte read once above them);
// the build makes a switch of 1 and 2 (lowered 1 first) and joins state 3 to the default arm
// (the switch formation of round 388D's notes; with state 3 its own arm all four become one switch)
// Tried (672C): the 1 arm first: the switch compares 2 then 1 as the base (168 bytes, 28/54), state 3 still
// joined to the default; the byte read once into a local: state 3 threaded but folded (`or 8`), 152 bytes.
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

/* derived name: the state FUN_00ede020 sets: 8 bytes of its frame (the state
 * at rbp-0x20 under the guard at rbp-0x18, the volume kept at rbp-0x24), of
 * which the state alone is written; what the other four hold is not traced */
struct SndxStateChange00ede020 { /* derived name */
    int state;
    int unknown4;
};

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
