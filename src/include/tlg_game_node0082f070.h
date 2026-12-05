/* src/include/tlg_game_node0082f070.h: a node of a tree that is brought to
 * a state step by step, its children first (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_NODE0082F070_H
#define TLG_GAME_NODE0082F070_H

#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_types.h"

/* derived names: the object at +0x118 of the node below: flags at +0x24 */
struct Owner0082f070 { /* derived name */
    u8 unknown0[0x24];
    unsigned flags; /* +0x24 */
};

/* derived names: a node of a tree, a named object (the name at +0xc is
 * added to the names of the node it is stepped for, FUN_0082e290): its
 * children an array at +0x38, its state at +0x24 (0 to 3, the callback
 * FUN_0082ee90 dispatches on it) and the state asked for at +0x28. One
 * class over the two views of rounds 365B and 448 (FUN_0082f070,
 * FUN_0082ee90), merged in round 811D. */
struct Node0082f070 : public Object016b9108 /* derived name */
{
    /* +0x24: the state, 0 to 3. Volatile: the callback FUN_0082ee90 polls
     * it, and every read of it is its own load, kept apart from its
     * compare and read again with no store between (0x82e319 and 0x82e35e,
     * `mov eax, [r12+0x24]; cmp eax, 3` then `mov eax, [r12+0x24]; cmp eax,
     * 2`; 0x82f0af) */
    volatile int state;
    int request; /* +0x28: the state asked for (2 or 3) */
    u8 unknown2c[0x4];
    /* +0x30: the stages the node is for, tested against the current
     * stage's name (the name at +0x24 of the record at +0x100 of
     * D_57c9390): the node is stepped where this text holds that name, or,
     * for a text that starts with '~', where it does not; the empty name
     * for any stage */
    Name stage30;
    Array05943280<Node0082f070 *> children; /* +0x38 */
    u8 unknown50[0x60];
    Array05943280<Name> names; /* +0xb0: the names of the nodes it was stepped for */
    u8 unknownC8[0x8];
    int unknownD0; /* +0xd0 */
    u8 unknownD4[0x2c];
    int unknown100; /* +0x100: cleared when the node reaches state 3 */
    u8 unknown104[0x4];
    int unknown108; /* +0x108: set when the node is stepped as a root */
    int steps10c;   /* +0x10c: raised at each step that reaches state 3 */
    u8 unknown110[0x8];
    Owner0082f070 *owner; /* +0x118 */
    u8 unknown120[0x8];
    Array05943280<void *> pending128; /* +0x128: emptied when the node reaches state 3 */
};

void FUN_0082f070(Node0082f070 *node);                                   /* derived name */
void FUN_0082de00(Node0082f070 *node);                                   /* derived name */
int FUN_0082e290(Node0082f070 *node, Node0082f070 *parent, int unknown); /* derived name */
int FUN_0082ee90(Node0082f070 *node);                                    /* derived name */

#endif
