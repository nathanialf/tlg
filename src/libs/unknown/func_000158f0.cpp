/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: 20 of 140 equal, 123 by shape (496 bytes for 487), one class: the loop's
// counters. The next index has the base's counter stepped by 1 << 32, its sar and its select
// (0x15993, 0x159b2, 0x159be), but LSR steps a pointer and counts down where the base indexes
// the entries and adds the index to the negated count (0x159a0, 0x159ab, 0x15a60) and holds
// the allocator's address in a register (0x1598c). The next index written as a conditional
// gives 46 of 140 equal, 128 by shape (456 bytes): the index, the negated count and the held
// address, but no shifted counter.
/* derived name: entries given back under the lock: each marked free and
 * linked to the next one given (the last to the first), its values' storage
 * shrunk, then the whole run put at the head of the free entries. The next
 * index is inferred to be a remainder: LLVM 3.3 rewrites (i + 1) % count in
 * such a loop to the select the base holds at 0x159b6 (SimplifyIndVar.cpp,
 * eliminateIVRemainder). */
void FUN_000158f0(Object00015700 *self, void *pointer, int count)
{
    if (count > 0) {
        Object00015700::Entry *const *entries =
            static_cast<Object00015700::Entry *const *>(pointer);
        self->lock.enter();
        for (int i = 0; i < count; i++) {
            Object00015700::Entry *entry = entries[i];
            entry->state = -2;
            entry->next = entries[(i + 1) % count];
            entry->values.optimizeCapacity();
        }
        entries[count - 1]->next = self->freeEntries;
        self->freeEntries = entries[0];
        self->lock.leave();
    }
}
