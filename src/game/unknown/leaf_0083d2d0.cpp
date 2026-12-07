/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0083d5c0.h"

extern const Type00503fb0 *D_593a6c0; /* derived name: the class of the nodes collected */

/* derived names: every node under `node`, at any depth, of the class
 * D_593a6c0 points to, added to the collector's nodes once each; each child
 * held by a reference of its own while it is looked at and searched */
// NONMATCHING: 684 bytes for 748 in a mini with func_00503fb0.cpp and func_00c14bc0.cpp (round 1365C:
// the unsigned counter gives the base's `movsxd rax, r12d` per read and `jb`; the add taking the
// node's pointer and holding its own reference gives the second count raise in the base's form,
// `test; je; cmp 0xdeadc0de; je; lea; lock inc`, and the collector in r15). Left: the node is kept in
// r14 and copied to rbx where the base keeps it in r13 and spills it at [rbp-0x30]; after the append
// the base releases the add's reference with a test and a call (`test; jne; jmp`) where the build
// has one path, 64 bytes short. Next: the append's copy against the add's own reference
void FUN_0083d2d0(Object0083d5c0 *self, Object016b85e0 *node)
{
    if (!node)
        return;
    for (unsigned i = 0; i < node->childCount; ++i) {
        Ref00503fb0<Object016b85e0> child(node->childAt(i));
        if (child.get()->isKindOf(D_593a6c0))
            self->add(child.get());
        FUN_0083d2d0(self, child.get());
    }
}
