/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0083d5c0.h"

extern const Type00503fb0 *D_593a6c0; /* derived name: the class of the nodes collected */

/* derived names: every node under `node`, at any depth, of the class
 * D_593a6c0 points to, added to the collector's nodes once each; each child
 * held by a reference of its own while it is looked at and searched */
// NONMATCHING: 716 bytes for 748 in a mini with func_00503fb0.cpp and func_00c14bc0.cpp (round
// 2150C). The add's region is the base's (0x83d376 to 0x83d517: AtomicRef0045c470 by value, as
// FUN_00911230's). Left: the child's null test after the add. The base sends the edge from the
// in-line destroy (`call [rax+0x10]` at 0x83d4d5) to the tail shared with the children not added,
// where the child may be null (0x83d4e0, `test r14, r14` at 0x83d4eb); the build knows it is not
// null there (the vtable was read through it) and sends it to the other copy, so in the base the
// object destroyed is another value than the child tested. The node and the child have each
// other's register (r13, r14). A child held by AtomicRef0045c470 and passed as it is: the same.
void FUN_0083d2d0(Object0083d5c0 *self, Object016b85e0 *node)
{
    if (!node)
        return;
    for (unsigned i = 0; i < node->children.size(); ++i) {
        Ref00503fb0<Object016b85e0> child(node->childAt(i));
        if (child.get()->isKindOfInLine(D_593a6c0))
            self->add(AtomicRef0045c470<Object016b85e0>(child.get()));
        FUN_0083d2d0(self, child.get());
    }
}
