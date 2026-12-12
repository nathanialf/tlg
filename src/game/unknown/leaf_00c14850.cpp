/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"

/* the append unless present, out of line in leaf_00c149a0.cpp (the base
 * calls it, 0xc14928) */
extern template void Array05943280<int>::addUnique(const int &);

/* derived names: every entry after `start` whose parent is `start` or one
 * of its descendants already found, added to `found` (the parents' array
 * holds each entry's parent index, -1 for a root, parents before their
 * children): a mark per entry in a block of the thread's heap, held in a
 * locked array (its heap index read and its lock word stored at entry,
 * 0xc14878..0xc14895, as the arrays FUN_00d4a7a0 makes) */
void FUN_00c14850(const Array05943280<int> *parents, int start,
                  Array05943280<int> *found) /* derived name */
{
    Array01343a80<int> marked;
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
