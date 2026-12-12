/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5948180; /* derived name: a component's type (leaf_00e7c590.cpp) */

/* derived names: the object a component of D_5948180's type holds at
 * +0xa0, bit 1 of its byte at +0x40 tested */
struct Object00537910 { /* derived name */
    u8 unknown0[0x40];
    u8 flags40; /* +0x40 */
};

struct Component00537910 : Component00503fb0 { /* derived name */
    u8 unknown34[0x6c];
    Object00537910 *unknowna0; /* +0xa0 */
};

/* derived name: every component of D_5948180's type (or one derived from
 * it) in a node and the tree below it whose object at +0xa0 has bit 1 of
 * its flags set, appended to `found` unless it holds it already: the
 * node's first such component under its reader count, then each child in
 * turn (+0x40, count +0x48) by the same call; nothing for a null node */
// NONMATCHING: 142/147 in a probe with func_00503fb0.cpp and func_00c14bc0.cpp, 540 bytes as the base: the
// held reference's release compares the count through the address the raises use (`cmp dword ptr [rbx],
// 0xdeadc0de`) where the base forms it again (`cmp dword ptr [r15 + 8]`, 0x537a8c); with Ref00503fb0 the copy's
// raise is a call at stage 1 and keeps its null test at the link (round 1123C, 4 compiles)
void FUN_00537910(Array05943280<AtomicRef0045c470<Component00537910>> *found, Object016b85e0 *node)
{
    if (!node)
        return;
    Component00537910 *component = static_cast<Component00537910 *>(node->component(D_5948180));
    if (component && component->unknowna0 && (component->unknowna0->flags40 & 2)) {
        AtomicRef0045c470<Component00537910> reference(component);
        if (!found->contains(reference))
            found->push(reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00537910(found, node->childAt(i));
}
