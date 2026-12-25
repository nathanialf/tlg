/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* A slot link without the two flag bits it keeps low (derived name). */
static hkSlot *untagSlot(const void *link) /* derived name */
{
    return reinterpret_cast<hkSlot *>(reinterpret_cast<hkUlong>(link) & ~hkUlong(3));
}

/* The list is left as it is, flag bits and all, when it holds no slot: the
 * store of null sits on the walk's path only (0x93581 and 0x93541 jump past
 * it). */
// NONMATCHING: the loop's two loads: the base reads the next link before the
// slot's vptr (0x93590, `mov rbx, [rdi+8]; mov rax, [rdi]`), this reads the
// vptr first, as the same loop inlined into FUN_00093530 does in the base
// (0x93550). The scheduler glues two loads of one base and chain in offset
// order (ClusterNeighboringLoads); the base's loads come from two copies of
// the slot (LoopRotate's twin phis), which the last SimplifyCFG of the -O2
// pipeline merges in every form compiled (docs/NOTES.md, Round 34).
// Round 2478X: selection's list has one PHI under both loads and the IR one
// integer phi with two inttoptr casts of it. Round 2480X: the walk fed the
// raw link (`while (hkSlot *slot = untagSlot(link))` under the outer test)
// keeps the vptr first and adds a second test (`cmp rdi, 4; jb` ahead of the
// mask, 22 instructions): the base's one test at 0x9357d is the loop entered
// with the untagged slot, as here.
void FUN_00093570(Signal00093530 *self) /* derived name */
{
    hkSlot *slot = untagSlot(self->slots);
    if (slot) {
        while (slot) {
            hkSlot *next = untagSlot(slot->next);
            delete slot;
            slot = next;
        }
        self->slots = 0;
    }
}

Signal00093530::~Signal00093530()
{
    if (FUN_00009c10()) {
        FUN_00093570(this);
    }
}
