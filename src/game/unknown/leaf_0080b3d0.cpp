/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the node FUN_0080b3d0 links its children for (made by
 * FUN_0080fb80, which clears +0x238 and calls it when the children's count
 * differs from +0x23c): the count linked last at +0x23c and the links held
 * at +0x240 */
struct Node0080b3d0 : public Object016b85e0 {   /* derived name */
    int unknown238;                             /* +0x238 */
    unsigned linkedCount;                       /* +0x23c */
    AtomicRef0045c470<Object016bdb18> links240; /* +0x240 */
};

/* the type of Object016ae2c8 (leaf_0080ad50.cpp) and the name its children
 * are linked under (func_0080fa00.cpp) */
extern Type059458a8 *D_581abf0;
extern Name D_581af1c;

/* derived name: when the children's count has changed since the last call,
 * the node's links (made with room for 64 the first time) are emptied
 * (FUN_01367fa0) and taken out of the list at 0x59396d0, last first, each
 * as many times as it is counted; then every child of the type of
 * Object016ae2c8 is linked under the name at 0x581af1c and its own name,
 * and the count kept */
void FUN_0080b3d0(Node0080b3d0 *node)
{
    if (node->linkedCount == node->children.size())
        return;
    if (!node->links240.get())
        node->links240.set(FUN_00c63220(0x40));
    FUN_01367fa0(node->links240.get());
    const Object016bdb18 *linked = node->links240.get();
    if (linked && linked->links.size() != 0) {
        Dispatcher00c644d0 *links = D_59396d0;
        for (int i = linked->links.size() - 1; i >= 0; --i) {
            const Link00c63970 &link = node->links240.get()->links.at(i);
            for (unsigned n = link.count; n != 0; --n)
                FUN_00c63970(links, link.first, link.second, node->links240);
        }
    }
    const unsigned count = node->children.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016b85e0 *child = node->childAt(i);
        if (child && child->isKindOf(D_581abf0))
            FUN_00c633b0(D_59396d0, D_581af1c, child->name, node->links240);
    }
    node->linkedCount = node->children.size();
}
