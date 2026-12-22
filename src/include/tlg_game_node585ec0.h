/* src/include/tlg_game_node585ec0.h: the node FUN_00585ec0 dispatches the
 * children of and FUN_00bde500 picks them from (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NODE585EC0_H
#define TLG_GAME_NODE585EC0_H

#include "tlg_game_node.h"

/* derived name: a node a node of FUN_00585ec0's kind refers to: a counted
 * object whose kind the owner's table is indexed by (Node583950's +0x24) */
class Child585ec0 : public Object016b9108 /* derived name */
{
};

/* derived names: a node holding counted references to other nodes, the
 * array at +0x28 and its count (an int) at +0x30; each child has a start
 * time (+0x48) and an end time (+0x60, negative when it ends where the next
 * starts), the node a span from +0x40 to +0x44 (FUN_00bde500) */
struct Node585ec0 { /* derived name */

    /* the node at an index, null for an index outside the array, read under
     * a reference of its own (raised and dropped before the answer is used:
     * 0x585fa5 to 0x58601f; the count read at the object again after the
     * raise, `cmp dword [r12+8], 0xdeadc0de` at 0x585fbd, as a copy of a
     * reference does); the index by reference: its load is the compare's
     * first operand (`cmp eax, [rbx+0x30]; jge` at 0x585f88, 0x58603a,
     * 0xe031d1 and 0xe03288), where an argument is put second */
    Child585ec0 *child(const int &index) const
    {
        if (index >= 0 && index < count) {
            const Ref00503fb0<Child585ec0> held(children[index]);
            return held.get();
        }
        return 0;
    }

    u8 unknown0[0x28];
    Ref00503fb0<Child585ec0> *children; /* +0x28 */
    int count;                          /* +0x30 */
    u8 unknown34[0xc];
    float begin;   /* +0x40 */
    float end;     /* +0x44 */
    float *starts; /* +0x48 */
    u8 unknown50[0x10];
    float *ends; /* +0x60 */
};

/* derived name: the two indices of the node's children its value (a time)
 * selects, -1 each when none */
void FUN_00bde500(Node585ec0 *node, const void *value, int *first, int *second);

#endif
