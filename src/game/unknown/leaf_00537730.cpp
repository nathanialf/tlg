/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_59453d0; /* derived name */
extern const char D_15714ce[9];       /* "_furBody" */

/* derived name: the nodes of a tree whose type is D_59453d0's (or derives
 * from it) and whose name holds "_furBody", each added once to the list
 * (a counted reference held for the add; the count read once, `test r12,
 * r12` before the search, as push() reads it), the node before its children,
 * each child's tree in turn (the index signed: `movsxd` under the unsigned
 * count, read again after each). FUN_00534650 calls it on its root. */
// NONMATCHING: 112/134 in a probe with func_00503fb0.cpp and func_00c14bc0.cpp, 472 bytes for the base's 474
// (round 1123C: with AtomicRef0045c470 elements the copy raises in line, push() is in line at stage 1 and the
// copy's null test folds; with Ref00503fb0 it was 83/134). Left: FUN_00537910's residual, the held reference's
// release compares the count through the raise's address where the base forms it again (`cmp dword ptr [r13 + 8],
// 0xdeadc0de` at 0x53786c), 2 bytes of the size
void FUN_00537730(Array05943280<AtomicRef0045c470<Object016b85e0>> *list,
                  Object016b85e0 *node) /* derived name */
{
    if (!node)
        return;
    if (node->isKindOf(D_59453d0) && strstr(node->name.string(), D_15714ce)) {
        AtomicRef0045c470<Object016b85e0> reference(node);
        if (!list->contains(reference))
            list->push(reference);
    }
    for (int i = 0; i < node->children.size(); ++i)
        FUN_00537730(list, node->childAt(i));
}
