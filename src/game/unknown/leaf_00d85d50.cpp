/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_59453d0; /* derived name: the type of the children searched */
extern Type00503fb0 *D_5948180;       /* derived name: the type of the component answered */

/* derived names: what the walk below is given (FUN_00d826c0 builds it on
 * its frame, 0xd82ec2: sixteen bytes of zero, then a counted copy of a
 * name): the component found, and the name looked for at +0x10 */
struct Search00d85d50 {       /* derived name */
    Component00503fb0 *found; /* +0x0 */
    u8 unknown8[8];
    Name name; /* +0x10 */
};

/* derived name: the next child of the node, from `*cursor` on, whose type
 * is `type` or derives from it, `*cursor` left after it; a null `cursor`
 * starts at the first child and records nothing (0xc578b2, 0xc578f5). */
Object016b85e0 *FUN_00c57870(Object016b85e0 *node, const Type00503fb0 *type,
                             int *cursor); /* derived name */

/* derived names: depth first from a node: each child of the type the
 * pointer at 0x59453d0 holds whose name at +0x210 is the one looked for
 * gives its first component of the type the pointer at 0x5948180 holds
 * (null without one, and the last such child's stands); then every child
 * is walked the same way. One index serves both loops, and the search
 * holds its address. */
void FUN_00d85d50(Object016b85e0 *node, Search00d85d50 *search) /* derived name */
{
    int index = 0;
    while (Object016b85e0 *child = FUN_00c57870(node, D_59453d0, &index)) {
        if (child->name210 == search->name)
            search->found = child->componentLocked(D_5948180);
    }
    for (index = 0; index < node->children.size(); ++index)
        FUN_00d85d50(node->childAt(index), search);
}
