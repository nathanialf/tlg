/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00481ec0.h"

extern const Name D_57d6b70; /* derived name */

/* derived name: a soldier's bit cleared from a mask, the word exchanged until
 * no other thread changed it between the read and the exchange */
static inline void clearBit(volatile u64 *mask, int number)
{
    const u64 bit = 1ull << (number & 31);
    s64 old;
    do
        old = *mask;
    while (compareAndSwap64((s64 *)mask, old, old & ~bit) != old);
}

/* derived names: the soldier taken off the holder: its index among the
 * references (-1 when it is not there), its bit cleared from the mask of
 * the record at +0x50's +0x18 (when there is one) and from the holder's own
 * at +0x148, the count at +0x150 lowered when the soldier's state has its
 * flag, the reference removed and the count at +0x30 lowered; then
 * FUN_00481c10 with the name at 0x57d6b70, the manager's count at +0xc0
 * lowered and FUN_004aebc0 on it. The counterpart of FUN_00481a70. */
// NONMATCHING: 28/124 in a mini with func_00cbb000.cpp and leaf_004aebc0.cpp, 468 bytes for 469: every
// block, test and call the base's. Left: the number's address (+0x3a0) is PRE'd by GVN into
// both ways to the second clear (`lea r8, [rbx+0x3a0]`, the index in r9d where the base keeps
// r8d and reads `[rbx+0x3a0]` twice; a sequentially consistent exchange compiles the same), and
// FUN_004aebc0 a tail call where the base calls it (no local escapes here at the unit stage).
// Lead: an opaque call at the unit stage between the clears taking a local's address
// (round 1322B: TailCallElim leaves a call after an alloca's escape untagged, the LTO pipeline has no
// TailCallElim, and an inlined call keeps the lesser tail kind of its site, InlineFunction.cpp:1124)
void FUN_00481ec0(Object00481ec0 *holder, SimpleSoldierAi2Ext *soldier) /* derived name */
{
    int index = -1;
    const int count = holder->soldiers.size();
    for (s64 i = 0; i < count; ++i) {
        if (holder->soldiers[i].get() == soldier) {
            index = i;
            break;
        }
    }
    if (soldier) {
        if (Mask00481ec0 *record = holder->unknown50->unknown18)
            clearBit(&record->mask570, soldier->number3a0);
        clearBit(&holder->mask148, soldier->number3a0);
    }
    if (soldier->state390 && soldier->state390->unknown37)
        __sync_fetch_and_sub(&holder->count150, 1);
    holder->soldiers.removeAt(index);
    --holder->count30;
    FUN_00481c10(holder, soldier, D_57d6b70);
    Manager004ae010 *manager = holder->unknown88;
    --manager->unknownC0;
    FUN_004aebc0(manager);
}
