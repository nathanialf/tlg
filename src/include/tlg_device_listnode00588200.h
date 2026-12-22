/* src/include/tlg_device_listnode00588200.h: the nodes the handlers
 * FUN_00588200, FUN_00c0e250, FUN_005890d0 and FUN_00c0ec50 are given (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_DEVICE_LISTNODE00588200_H
#define TLG_DEVICE_LISTNODE00588200_H

#include "tlg_device_thunk.h"

/* derived names: a node of the kind FUN_00588200 and FUN_00c0e250 are
 * given: the node whose state they reset and hand on at +0x28, the nodes
 * they walk at +0x60 */
struct ListNode588200 { /* derived name */
    u8 unknown0[0x28];
    Node583950 *child; /* +0x28 */
    u8 unknown30[0x30];
    Node583950 **children; /* +0x60 */
    unsigned count;        /* +0x68 */
};

/* derived names: a node of the kind FUN_005890d0 and FUN_00c0ec50 are
 * given: the node whose state they reset and hand on at +0x58, the
 * arguments of the call they append at +0x68, the nodes they walk at +0xc8 */
struct ListNode005890d0 { /* derived name */
    u8 unknown0[0x58];
    Node583950 *child; /* +0x58 */
    u8 unknown60[0x8];
    CallArguments583950 arguments; /* +0x68 */
    u8 unknown78[0x50];
    Node583950 **children; /* +0xc8 */
    unsigned count;        /* +0xd0 */
};

/* derived names: what such a node keeps in the owner's list: the time
 * since its state left 0, the same in thirtieths of a second (0x14d9860,
 * 0x14d6498: 30.0) and the walks made */
struct ListValue005890d0 { /* derived name */
    float time;
    float frames; /* +0x4 */
    int walks;    /* +0x8 */
};

void FUN_00c0c640(ListNode588200 *node, void *argument);          /* derived name */
int FUN_00c059a0(ValueOwnerBase583950 *self, void *node);         /* derived name */
int FUN_00c09230(void *vm, const CallArguments583950 *arguments); /* derived name */

/* derived name: each node a node of the list holds walked by FUN_00c059a0
 * with an 'XFIT' owner built from the 'XAIT' one: its handlers at +0x158, or
 * else the default table made on the stack. A function of its own, in line in
 * its four users: the table's storage ends with it, before the held node is
 * handed on (FUN_005890d0's three ways past the hand-over, 0x589447,
 * 0x589450 and 0x58945d, go straight to the last read of the state) */
template <class ValueOwner, class Owner, class Node>
static inline void walkValues(const Owner &builder, const Node *node, int depth) /* derived name */
{
    HandlerTable583950 table;
    Handler583950 *handlers = builder.valueHandlers;
    if (!handlers) {
        table.setValueDefaults();
        handlers = table.handlers;
    }
    Node583950 **const end = node->children + node->count;
    for (Node583950 **it = node->children; it != end; ++it) {
        Node583950 *walked = *it;
        ValueOwner owner(builder, handlers, depth);
        FUN_00c059a0(&owner, walked);
    }
}

#endif
