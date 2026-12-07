/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* the append unless present, out of line in leaf_00c149a0.cpp (the base
 * calls it, 0xc14928) */
extern template void Array05943280<int>::addUnique(const int &);

/* derived names: every entry after `start` whose parent is `start` or one
 * of its descendants already found, added to `found` (the parents' array
 * holds each entry's parent index, -1 for a root, parents before their
 * children): a mark per entry in a block of the thread's heap */
// NONMATCHING: 390 bytes for 329 in a mini (this unit, leaf_0139e0d0.cpp, leaf_00ebf3f0.cpp,
// leaf_00c149a0.cpp and a second caller of addUnique, which keeps it out of line): the search loop is
// the base's instruction for instruction. Left: the base reads the heap's index at the entry (before
// the count) and stores a 0 to a slot of its own beside the argument's temporary ([rbp-0x34], never
// read), and gives the block back with calls (slot 6, free) before one guard check; here the index is
// read in the allocating block and the releases are tail calls after the guard (the link's inline of
// FUN_00ebf3f0). Lead: the marks a local whose release is releaseBlock in this unit, not an array.
void FUN_00c14850(const Array05943280<int> *parents, int start,
                  Array05943280<int> *found) /* derived name */
{
    Array05943280<int> marked;
    marked.resize(parents->size());
    for (unsigned i = 0; i < marked.size(); ++i)
        marked[i] = 0;
    marked.at(start) = 1;
    for (unsigned i = start + 1; i < parents->size(); ++i) {
        const int parent = parents->at(i);
        if (parent != -1 && marked.at(parent)) {
            marked.at(i) = 1;
            found->addUnique(i);
        }
    }
}
