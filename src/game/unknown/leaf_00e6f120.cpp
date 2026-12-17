/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the names of the node's children (the children at +0x40,
 * their count at +0x48) appended to the array (FUN_01344a20, the array's
 * add) when no type is given or the child's type is `type` or derives from
 * it; with `deep`, each child's own children first. Each child is held by
 * a counted reference of its own meanwhile. Called from FUN_00e6dc50 and
 * itself. The type's walk is in line (isKindOfInLine):
 * with the out-of-line walk the loop is unswitched on `deep` another way
 * (573 bytes against 525). */
void FUN_00e6f120(Array05943280<Name> *names, Object016b85e0 *node, const Type00503fb0 *type,
                  int deep)
{
    for (Ref00503fb0<Object016b9108> *it = node->children.begin(),
                                     *last = it + node->children.size();
         it != last; ++it) {
        Ref00503fb0<Object016b85e0> child(static_cast<Object016b85e0 *>(it->get()));
        if (deep)
            FUN_00e6f120(names, child.get(), type, deep);
        if (!type || child.get()->isKindOfInLine(type))
            names->add(child.get()->name);
    }
}
