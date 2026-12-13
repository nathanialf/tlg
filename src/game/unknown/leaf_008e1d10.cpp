/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived name: marks the node's tree: the children first, from the last
 * (each given to this function, 0x8e1d40), then, under the node's writer
 * lock, each component from the last held by a counted reference while bit
 * 7 of its flags at +0x16 is set (0x8e1e43), and last the node's own (`or
 * byte [r14+0x16], 0x80` at 0x8e1f0c) */
// NONMATCHING: mini (+func_00c14bc0) 69/147: the base tests the released mark again after the flag store
// (0x8e1e48, both paths merged at the `or`); here the store is seen, GVN forwards the count on the released
// path and JumpThreading duplicates the `or` into it. Lead: a flag set the per-unit passes cannot see (out
// of line until the link, as raiseReference); and a signed index (the base's `[rax+rbx*8-8]`, operator[]
// zero-extends).
void FUN_008e1d10(Object016b85e0 *node) /* derived name */
{
    for (int i = node->children.size(); i > 0; --i)
        FUN_008e1d10(node->childAt(i - 1));
    node->readers.lockWrite();
    for (int i = node->components.size(); i > 0; --i) {
        Ref00503fb0<Object016b9108> component = node->components[i - 1];
        component.get()->flags16 |= 0x80;
    }
    node->readers.unlockWrite();
    node->flags16 |= 0x80;
}
