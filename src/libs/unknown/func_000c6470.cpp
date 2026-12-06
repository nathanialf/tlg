/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_algorithm.h"
#include "tlg_lib_unknown.h"

/* The pair index of every two cells, filled by the space splitter's
 * constructor (0x605b0's file); a missing cell (0xff) is row or column 0. */
extern u8 D_57c1660[17 * 17];

/* Marks the gathered entries whose key the sorted key list holds (a merge of the two sorted
 * lists): each gets its cell pair and the key 0xffff, and the count of marked entries grows; then
 * the entries from the first one not yet taken on are sorted again. */
void ConstraintGather000c5e30::FUN_000c6470(const hknpWorld *world,
                                            const hknpConstraint *constraints,
                                            const hkArray<u32> &keys)
{
    const int numEntries = entries.getSize();
    const int numKeys = keys.getSize();
    int i = numEntries10;
    int j = 0;
    while (i < numEntries && j < numKeys) {
        while (i < numEntries && entries[i].key < keys[j]) {
            i++;
        }
        while (i < numEntries && entries[i].key == keys[j]) {
            Entry &entry = entries[i];
            const hknpConstraint &constraint = constraints[entry.constraintId.value];
            const u8 cellA = world->bodyManager.activeBodyCellIndices[constraint.bodyIdA];
            const u8 cellB = world->bodyManager.activeBodyCellIndices[constraint.bodyIdB];
            entry.cellPair = D_57c1660[((cellB + 1) & 0xff) * 17 + ((cellA + 1) & 0xff)];
            entry.key = 0xffff;
            unknown14++;
            i++;
        }
        if (i < numEntries) {
            while (j < numKeys && entries[i].key > keys[j]) {
                j++;
            }
        }
    }
    D_16dc078->timerBegin("TtSort");
    hkAlgorithm::explicitStackQuickSort(
        entries.data + numEntries10, entries.getSize() - numEntries10, hkAlgorithm::less<Entry>());
    D_16dc078->timerEnd("Et");
}
