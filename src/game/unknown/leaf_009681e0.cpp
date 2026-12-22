/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1208.h"

/* derived names: slot 11 of the vtable at 0x16b1208 (its pointer at
 * 0x16b1270): under the lock at +0x60, each entry whose source has data to
 * start is started: +0xe0 one and +0xf0 zero, slot 0 of each object in its
 * array at +0x80 called, its target remade (FUN_009598b0), then bit 1 of
 * its flags set and bits 2 and 3 cleared; the entries and their count read
 * again after each one started */
void Object016b1208::slot11()
{
    lock60.lock();
    for (u32 i = 0; i < count58; ++i) {
        Entry016b1208 &entry = entries50[i];
        if (entry.source->data->unknown10 == 0)
            continue;
        entry.unknowne0 = 1;
        entry.unknownf0 = 0;
        const unsigned n = entry.items80.size();
        for (unsigned j = 0; j < n; ++j)
            entry.items80.at(j)->slot0();
        FUN_009598b0(entry.unknown40);
        if (!(entry.flagse4 & 2))
            entry.flagse4 |= 2;
        entry.flagse4 &= ~0xcu;
    }
    lock60.unlock();
}
