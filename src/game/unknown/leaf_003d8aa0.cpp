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

// NONMATCHING: 444 bytes against 432 (mini with func_00503fb0.cpp, round 1633B: the views now
// AnimationState and BhvSwitch, identical); round 620E's control for selnull-01: the named object's
// walk and its found pointer tested after the loop (`test r15, r15; je`, no flag) are the base's
// under the installed compiler and under selnull-01 alike. Left: the search's loop. The base
// has one copy of the type walk for 0x57fbe40, the first compare made again at the loop's end
// (the header block alone duplicated); the build has two whole copies (the unit's LoopRotate
// copies the out-of-line isKindOf call, and the link inlines both). Model, not compiled: the
// walk was inline at the unit stage in the base's source.
/* derived name: from the object the name names, when it is of the type at
 * 0x58b6970 (an AnimationState), down through the nodes at the owner's
 * index of each BhvSwitch (0x59381b0) to the first CustomAnimationClip
 * (0x57fbe40), which is
 * appended to `found`; nothing is appended when the index is past a group's
 * children or an object is of neither type */
void FUN_003d8aa0(Owner003d8aa0 *owner, const Name &name,
                  Array05943280<Object016b9108 *> &found) /* derived name */
{
    AnimationState *state = findNamed<AnimationState>(name, D_58b6970);
    if (!state)
        return;
    BhvNode *node = state->node.get();
    const int index = owner->index788;
    while (!node->isKindOf(D_57fbe40)) {
        if (!node->isKindOf(D_59381b0))
            return;
        BhvSwitch *choice = static_cast<BhvSwitch *>(node);
        if (index >= static_cast<int>(choice->nodes.size()))
            return;
        node = choice->nodes.at(index).get();
    }
    found.push(node);
}
