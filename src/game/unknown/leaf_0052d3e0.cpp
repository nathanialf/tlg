/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0052de90.h"

/* derived names: a worker's function (its address taken at 0x133de97): it
 * counts itself in through the int the pointer at +0x28 points to, takes
 * entries from the shared count at +0x18 (atomically, from the top) of the
 * list at +0x10 and calls slot 16 of each entry whose int at +0x30 is set
 * with the float at +0x19c of the object the pointer at 0x5938c40 holds
 * (read once), then counts itself out through the int at +0x20
 * (tlg_game_object0052de90.h). */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x19c];
    float unknown19c; /* +0x19c */
};

extern Object05938c40 *D_5938c40;

// The take (`mov eax, -1; lock xadd dword`) stays in the entry and at the latch, both reaching one test, by
// the tail-merge rule (tools/patches/llvm-3.7.1-tailmerge-01-narrow-atomic-ends-tail.patch, D96).
void FUN_0052d3e0(Work0052d3e0 *work) /* derived name */
{
    __sync_fetch_and_add(work->started, 1);
    float value = D_5938c40->unknown19c;
    List0052d3e0 *list = work->list;
    int count;
    while ((count = __sync_fetch_and_sub(work->remaining, 1)) > 0) {
        Entry0052d3e0 *entry = list->entries[count - 1];
        if (entry && entry->unknown30)
            entry->slot16(value);
    }
    __sync_fetch_and_add(work->finished, 1);
}
