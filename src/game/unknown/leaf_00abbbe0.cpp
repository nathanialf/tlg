/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_idholder00abbfd0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_5946a58; /* derived name */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */

/* bit 28 of the component's word at +0x64 cleared where it is set, flag 4
 * of its flags with it (`and ecx, 0xefffffff; cmp edx, ecx; je`) */
static inline void unflag(RigidBodyExt *component) /* derived name */
{
    const unsigned flags = component->nonContactGroup & ~0x10000000u;
    if (component->nonContactGroup != flags) {
        component->nonContactGroup = flags;
        component->flags |= 4;
    }
}

/* derived name: FUN_00abb6d0 undone: when the node has a component of the
 * type the pointer at 0x5946a58 holds and the holder is marked, that
 * component and those of the nodes the holder's names name are unflagged,
 * and the holder's mark and names are cleared */
// NONMATCHING: 1009 bytes for 993 in a mini with func_00503fb0.cpp, leaf_00ebf3f0.cpp,
// leaf_0139e0d0.cpp and func_00cbb000.cpp (round 1423C, 1 compile): every block and instruction
// class as the base's; left the first loop's registers: the found node in r14 for the base's rbx,
// the block in r9 for r10, the holder spilled to the frame (0x38 for 0x28) where the base copies
// it to r14 around the growth. Next: what orders the found node's value before the object's
void FUN_00abbbe0(Object016b85e0 *node, State003f4010 *holder)
{
    RigidBodyExt *component = static_cast<RigidBodyExt *>(node->component(D_5946a58));
    if (!component || !holder->marked)
        return;
    unflag(component);

    Array01343a80<Object016b85e0 *> nodes;
    for (unsigned i = 0; i < holder->names.size(); ++i)
        nodes.push(findNamed<Object016b85e0>(holder->names.at(i), D_5939080));
    for (unsigned i = 0; i < nodes.size(); ++i) {
        if (Object016b85e0 *other = nodes.at(i)) {
            if (RigidBodyExt *found = static_cast<RigidBodyExt *>(other->component(D_5946a58)))
                unflag(found);
        }
    }
    holder->marked = 0;
    holder->names.removeAll();
}
