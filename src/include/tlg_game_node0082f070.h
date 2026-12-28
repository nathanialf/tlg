/* src/include/tlg_game_node0082f070.h: a node of a tree that is brought to
 * a state step by step, its children first (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_NODE0082F070_H
#define TLG_GAME_NODE0082F070_H

#include "tlg_game_array.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_loader013b7c50.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the record at +0x100 of the object the pointer at
 * 0x57c9390 holds: the current stage's name at +0x24 */
struct Stage057c9390 { /* derived name */
    u8 unknown0[0x24];
    Name name24; /* +0x24 */
};

struct Game057c9390_100 { /* derived name */
    u8 unknown0[0x100];
    Stage057c9390 *stage100; /* +0x100 */
};

extern Game057c9390_100 *D_57c9390;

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
    Name region; /* +0x2c: the name between the brackets of "Region[%s]" (0x82deb0) */
    /* +0x30: the stages the node is for, tested against the current
     * stage's name (the name at +0x24 of the record at +0x100 of
     * D_57c9390): the node is stepped where this text holds that name, or,
     * for a text that starts with '~', where it does not; the empty name
     * for any stage */
    Name stage30;
    Name record34; /* +0x34: the record the region is read from (FUN_0082abe0) */
    Array05943280<Node0082f070 *> children; /* +0x38 */
    /* +0x50 and +0x80: the names FUN_0082e490 asks the loader for, one request each (0x82e69d,
     * 0x82e7d4); FUN_0082f340 walks both when the region goes */
    Array05943280<Name> names50;
    Array05943280<Name> values68; /* +0x68: a value for each name at +0x50 (FUN_0082f340) */
    Array05943280<Name> names80;  /* +0x80 */
    u8 unknown98[0x18];
    Array05943280<Name> names; /* +0xb0: the names of the nodes it was stepped for */
    u8 unknownC8[0x8];
    int unknownD0; /* +0xd0 */
    u8 unknownD4[0x24];
    int unknownF8; /* +0xf8: set, a node taken back is handed to FUN_0082f070 */
    int unknownFC; /* +0xfc: cleared when the node is taken back */
    int unknown100; /* +0x100: cleared when the node reaches state 3, set when it is taken back in state 1 */
    int unknown104; /* +0x104: FUN_0082bb10 tests and clears it; cleared with unknown100's setting */
    int unknown108; /* +0x108: set when the node is stepped as a root */
    int steps10c;   /* +0x10c: raised at each step that reaches state 3 */
    /* +0x110: the requests not yet done: set by exchange when they are made (0x82e5d0). Volatile: the
     * requests are done on the loader threads */
    volatile int waiting110;
    float time114; /* +0x114: the time the requests were made, in seconds (0x82e5ab) */
    AtomicRef0045c470<Object016b85e0> owner;       /* +0x118: the region, made by FUN_0082de80 */
    AtomicRef0045c470<GameObjectExt> component120; /* +0x120: its component */
    Array05943280<Request00e96620 *>
        pending128; /* +0x128: the requests; emptied when the node reaches state 3 */

    /* whether the node's stage text rules the current stage out: a text
     * names the stages the node is for, or, starting with '~', those it is
     * not for; none while no stage is current (FUN_0082e290, FUN_0082eee0) */
    bool outOfStage() const /* derived name */
    {
        if (stage30.index == 0)
            return false;
        const Name &stage = D_57c9390->stage100->name24;
        if (stage.index == 0)
            return true;
        const char *text = stage30.string();
        return (strstr(text, stage.string()) != 0) == (text[0] == '~');
    }
};

void FUN_0082e490(Node0082f070 *node);                                   /* derived name */
void FUN_0082f070(Node0082f070 *node);                                   /* derived name */
void FUN_0082de00(Node0082f070 *node);                                   /* derived name */
void FUN_0082de80(Node0082f070 *node);                                   /* derived name */
int FUN_0082e290(Node0082f070 *node, Node0082f070 *parent, int unknown); /* derived name */
int FUN_0082ee90(Node0082f070 *node);                                    /* derived name */
void FUN_0082eee0(Node0082f070 *node, Node0082f070 *parent);             /* derived name */
void FUN_0082e9f0(Node0082f070 *node, int unknown, int unknown2); /* derived name: not traced */

#endif
