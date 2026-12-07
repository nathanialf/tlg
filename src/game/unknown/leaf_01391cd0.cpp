/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: FUN_01391cd0 exchanges two references another thread may
 * replace (tlg_game_node.h's exchange over AtomicRef0045c470: a copy of the
 * first held, the first assigned from the second, the second from the
 * copy), out of line: the function template instantiated here until a
 * caller of it is written. The referenced class is not traced. */
class Value01391cd0 : public Object016b9108 /* derived name */
{
};

template void exchange<AtomicRef0045c470<Value01391cd0>>(AtomicRef0045c470<Value01391cd0> &,
                                                         AtomicRef0045c470<Value01391cd0> &);

/* derived name: the order the references are sorted in by FUN_01390fd0: by
 * the index of the referenced object's name, highest first (`cmp ebx,
 * [rdi+0xc]; ja`, unsigned) */
struct ByName01391ee0 { /* derived name */

    bool operator()(const AtomicRef0045c470<Value01391cd0> &a,
                    const AtomicRef0045c470<Value01391cd0> &b) const
    {
        return a.get()->name.index > b.get()->name.index;
    }
};

/* derived names: FUN_01391ee0, the heap adjustment of the sort FUN_01390fd0
 * makes over an array of references (the library's _Adjust_heap, its
 * _Push_heap in line, written out here because the tree has no
 * <algorithm>): the hole moved down to the larger child to the bottom, then
 * the value pushed back up from there, each move an assignment of a
 * reference */
// NONMATCHING: 267/278, 1057 bytes both (3 compiles): registers only in the two compares: the base loads
// the child into rbx and its key over it (`mov rbx, [r13+rax*8]; mov ebx, [rbx+0xc]`, the sibling in rdi), the
// build into rdi and r8; in the push the base reads the value after the parent's index. `b < a` is worse (114).
template <class T, class Diff, class Pred>
void adjustHeap(T *first, Diff hole, Diff bottom, T &value, Pred pred) /* derived name */
{
    const Diff top = hole;
    Diff index = 2 * hole + 2;
    for (; index < bottom; index = 2 * index + 2) {
        if (pred(first[index], first[index - 1]))
            --index;
        first[hole] = first[index];
        hole = index;
    }
    if (index == bottom) {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (Diff parent = (hole - 1) / 2; top < hole && pred(first[parent], value);
         parent = (hole - 1) / 2) {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

template void adjustHeap<AtomicRef0045c470<Value01391cd0>, long, ByName01391ee0>(
    AtomicRef0045c470<Value01391cd0> *, long, long, AtomicRef0045c470<Value01391cd0> &,
    ByName01391ee0);
