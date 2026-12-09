/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived name: the caller, of which only the child index at +0x788 is
 * read (`movsxd rcx, [r12+0x788]`) */
struct Owner003d8aa0 { /* derived name */
    u8 unknown0[0x788];
    int index788; /* +0x788 */
};

/* derived name: from the object the name names, when it is of the type at
 * 0x58b6970 (an AnimationState), down through the nodes at the owner's
 * index of each BhvSwitch (0x59381b0) to the first CustomAnimationClip
 * (0x57fbe40), which is
 * appended to `found`; nothing is appended when the index is past a group's
 * children or an object is of neither type. The search's first test is
 * the walk in line (tlg_game_type.h's isKindOfInLine): the base has one copy
 * of that walk, its first compare alone made again at the loop's end, which
 * is the unit's loop rotation over a walk it sees; the append is inside the
 * loop (its store is in both of its arms, 0x3d8c1d and 0x3d8c3d: the store's
 * block ends in a jump and the code generator duplicates it) */
void FUN_003d8aa0(Owner003d8aa0 *owner, const Name &name,
                  Array05943280<Object016b9108 *> &found) /* derived name */
{
    AnimationState *state = findNamed<AnimationState>(name, D_58b6970);
    if (!state)
        return;
    BhvNode *node = state->node.get();
    const int index = owner->index788;
    for (;;) {
        if (isKindOfInLine(node->type, D_57fbe40)) {
            found.push(node);
            return;
        }
        if (!node->isKindOf(D_59381b0))
            return;
        BhvSwitch *choice = static_cast<BhvSwitch *>(node);
        if (static_cast<int>(choice->nodes.size()) <= index)
            return;
        node = choice->nodes.at(index).get();
    }
}
