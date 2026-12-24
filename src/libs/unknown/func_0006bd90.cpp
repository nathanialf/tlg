/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* In line at its three places (0x6b879, 0x6b9a5 and 0x6bac5), at a cost of
 * 285: over the inliner's 225 and under the 325 of a function written
 * inline (docs/DECISIONS-3.md D174). */
inline void RefArrays0005a230::fireRun(u16 first, const EventInput &input, const hkCommand &event)
{
    for (u16 i = first; i != 0xffff; i = entries[i].next) {
        Entry &entry = entries[i];
        if (event.secondaryType == entry.eventType) {
            entry.signal.fire(input, event);
        }
    }
}

/* In line at both its places (0x6b984, 0x6baa5), at a cost of 75; the base
 * holds no copy of it alone. */
inline void RefArrays0005a230::fireBody(hknpEventBody body, int bodyIndex, EventInput &input,
                                        const hkCommand &event)
{
    if (body.bodyId < u32(array48.getSize())) {
        input.bodyIndex = bodyIndex;
        fireRun(array48[body.bodyId], input, event);
    }
}

void RefArrays0005a230::FUN_0006b820(const hkCommand &event)
{
    EventInput input;
    input.world = world;
    input.pointer18 = pointer18;
    input.pointer20 = pointer20;
    input.pointer28 = pointer28;
    input.bodyIndex = 0;
    flag58 = true;
    fireRun(array48[0], input, event);
    /* The types to 8 name two bodies, 10 to 18 one (0x5a651, 0x5a82d). */
    if (event.secondaryType <= 8) {
        for (int i = 0; i < 2; i++) {
            fireBody(static_cast<const hknpBinaryBodyEvent &>(event).bodies[i], i, input, event);
        }
    } else if (event.secondaryType >= 10 && event.secondaryType <= 18) {
        fireBody(static_cast<const hknpUnaryBodyEvent &>(event).body, 0, input, event);
    }
    flag58 = false;
    for (int i = 0; i < array60.getSize(); i++) {
        FUN_0006bd90(array60[i]);
    }
    array60.clear();
}

/* derived name: every entry of the run emptied, the last one linked to the
 * old free list, the run's first entry its new head. */
void RefArrays0005a230::FUN_0006bd90(u16 first)
{
    u16 index = first;
    Entry *entry;
    do {
        entry = &entries[index];
        FUN_00093570(&entry->signal);
        index = entry->next;
    } while (index != 0xffff);
    entry->next = freeHead;
    freeHead = first;
}
