/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016b85e0.h"

/* slot 6 of the node (0xc575d0), addChild's opposite: only a component
 * whose node is this one (+0x28, 0xc575fe to 0xc5760e) is taken out. The
 * node holds a reference to itself while it works (0xc57614 to 0xc57626,
 * dropped at 0xc577ef); a started component (+0x30) is stopped (its slot 8,
 * 0xc5763e) and the component told it has no node (slot 6 with null,
 * 0xc57649). Under the node's lock taken as the writer, the component's
 * place among the components is looked up through a temporary reference
 * (0xc5770e to 0xc5774f) and, when found, removed out of order (FUN_004af2b0,
 * 0xc577c0) and bit 1 of the flags set (0xc577c5) */
// NONMATCHING: 705 bytes against 672 (round 1948S, mini with leaf_004af2b0, func_00c14bc0, leaf_0139e0d0 and
// tlg_types.h's barrier with the memory clobber): every statement in the base's order; left is the register
// allocation around the writer lock: the base keeps 0x10000 in r14d for both exchanges (0xc5764c, 0xc57702), spills
// `this` at [rbp-0x88] before `lea r13` (0xc5765c, FUN_00c573b0's class) and keeps the components' address in rdi
// across the search and the drop (0xc57730, 0xc5776a); here the constant is made again at each exchange.
// Round 1950S: 185 instructions on both sides (the bytes over are alignment padding); the constant is ONE value
// here too (MachineLICM and MachineCSE, %vreg24 [800r,1776B]) that the greedy allocator splits and rematerializes,
// `this` kept in rbx: the components' address (this+0x58) takes r15 for its whole range where the base has it in
// rdi, and the component goes to r12 for the base's r15 (trace: scratch s1950/r150/rc.ra1.txt).
void Object016b85e0::removeChild(Object016b9108 *child)
{
    Object01343880 *component = static_cast<Object01343880 *>(child);
    if (!component || !component->node || component->node != this)
        return;
    Ref00503fb0<Object016b85e0> self(this); /* derived name */
    if (component->unknown30) {
        component->unknown30 = 0;
        component->slot8();
    }
    component->FUN_01343880(0);
    readers.lockWrite();
    const int index = components.indexOf(Ref00503fb0<Object016b9108>(component));
    if (index >= 0) {
        components.removeUnordered(index);
        flags |= 2;
    }
    readers.unlockWrite();
}
