/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the node under `node` whose type is D_5948b00's (or
 * derives from it) and whose int at +0x260 is `id`: the node's children of
 * the type D_5939080 points to are walked with FUN_00c57870 and its cursor;
 * a child that is not the one looked for is searched in turn (the function
 * calls itself) unless its type is D_59453d0's or derives from it. Null
 * when no node has the id. */
struct Node00607090 : Object016b85e0 { /* derived name */
    u8 unknown238[0x28];
    int id; /* +0x260, derived name */
};

extern const Type00503fb0 *D_5939080; /* derived name: the node's type */
extern const Type00503fb0 *D_5948b00; /* derived name: the type of the node with an id */
extern const Type00503fb0 *D_59453d0; /* derived name: the type not searched */

Object016b85e0 *FUN_00607090(Object016b85e0 *node, const int &id) /* derived name */
{
    int cursor = 0;
    for (Object016b85e0 *child = FUN_00c57870(node, D_5939080, &cursor); child;
         child = FUN_00c57870(node, D_5939080, &cursor)) {
        if (child->isKindOf(D_5948b00) && static_cast<Node00607090 *>(child)->id == id)
            return child;
        if (!child->isKindOf(D_59453d0)) {
            if (Object016b85e0 *found = FUN_00607090(child, id))
                return found;
        }
    }
    return 0;
}
