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
// Round 1661E, the region read against the build (e1661/mdis.py): the build's append copy raises
// through the counted base (raiseReference, inlined by the link: `mov rax, r14; add rax, 8`), so
// the link's GVN cannot share its address with the release's (another type's path) and its last
// jump threading does not carry the copy's null test over the release's (the build tests r14
// twice, 0x16b and 0x184 of the object). The base's copy is the TYPED raise in line behind its
// null test (addReference's body on the node's own class): one `lea rbx, [r14+8]` for the raise
// and the release, the release's null test threaded away on both of the copy's edges and left
// to the found arm alone (0x83d420). Excluded by bytes (2 compiles, header restored): the
// array over AtomicRef0045c470 with pushUnique of a reference by value (704 bytes: growOwned's
// lookup, `movzx ecx, byte [rsi-0x10]; cmp ecx, 0xa`, is not the base's plain growth, and the
// handed reference's null state becomes a flag, `sete bl`); the same array with a local
// AtomicRef and contains() + push() (720 bytes, the flag again). What remains: an element copy
// that raises in line through the node's class while the local stays Ref00503fb0 (an append of
// the POINTER into an array of references, the element made by the pointer constructor, was
// not compiled).
void FUN_0083d2d0(Object0083d5c0 *self, Object016b85e0 *node)
{
    if (!node)
        return;
    for (unsigned i = 0; i < node->children.size(); ++i) {
        Ref00503fb0<Object016b85e0> child(node->childAt(i));
        if (child.get()->isKindOfInLine(D_593a6c0))
            self->add(child.get());
        FUN_0083d2d0(self, child.get());
    }
}
