/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0083d5c0.h"

extern const Type00503fb0 *D_593a6c0; /* derived name: the class of the nodes collected */

/* derived names: every node under `node`, at any depth, of the class
 * D_593a6c0 points to, added to the collector's nodes once each; each child
 * held by a reference of its own while it is looked at and searched */
// NONMATCHING: 732 bytes for 748, 79/189 in a mini with func_00503fb0.cpp and func_00c14bc0.cpp
// (round 1659E: the type walks in line, isKindOfInLine: 684 bytes and 9/189 before; the head, the
// walks and the three recursive calls are the base's now). Left, one region (0x83d420 to 0x83d472):
// the add's own reference: the base tests the node first (`test r14, r14; je 0x83d500`), forms the
// count's address once (`lea rbx, [r14+8]`) on both ways in and raises through it (`lock inc dword
// [rbx]`), then reloads the list and compares `[rbx]` with 0xdeadc0de; the build raises through a
// copy (`mov rax, r14; add rax, 8; lock inc [rax]`), tests the node after and compares through
// `[r14+8]`, 16 bytes short. Earlier rounds' findings stand (round 1365C: the unsigned counter, the
// add taking the node's pointer and holding its own reference). Next: the append's copy against
// the add's own reference (the count's address a value shared by the raise and the release).
void FUN_0083d2d0(Object0083d5c0 *self, Object016b85e0 *node)
{
    if (!node)
        return;
    for (unsigned i = 0; i < node->childCount; ++i) {
        Ref00503fb0<Object016b85e0> child(node->childAt(i));
        if (child.get()->isKindOfInLine(D_593a6c0))
            self->add(child.get());
        FUN_0083d2d0(self, child.get());
    }
}
