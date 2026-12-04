/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00537730: 83/134 in the module; the base's search keeps the count in r12d (`test r12, r12` before it); the residual is not worked further. */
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
void FUN_00537730(Array05943280<Ref00503fb0<Object016b85e0>> *list,
                  Object016b85e0 *node) /* derived name */
{
    if (!node)
        return;
    if (node->isKindOf(D_59453d0) && strstr(node->name.string(), D_15714ce)) {
        Ref00503fb0<Object016b85e0> reference(node);
        if (!list->contains(reference))
            list->push(reference);
    }
    for (int i = 0; i < node->childCount; ++i)
        FUN_00537730(list, node->childAt(i));
}
