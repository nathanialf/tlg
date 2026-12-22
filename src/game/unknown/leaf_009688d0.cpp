/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1208.h"

/* derived names: slot 24 of the vtable at 0x16b1208: under the lock at
 * +0x60, once (the word at +0x5c zero, then set), each entry whose bit 0 is
 * set has its bits 0 to 3 cleared, its target's bit set, +0xe0 one and
 * +0xf0 zero, and its target handed to FUN_00c5a160; the entries and their
 * count read again after each call */
void Object016b1208::FUN_009688d0()
{
    lock60.lock();
    if (unknown5c == 0) {
        unknown5c = 1;
        for (u32 i = 0; i < count58; ++i) {
            Entry016b1208 &entry = entries50[i];
            if (entry.flagse4 & 1) {
                entry.flagse4 &= ~3u;
                entry.unknown40->renderableFlags |= 1;
                entry.flagse4 &= ~0xcu;
                entry.unknowne0 = 1;
                entry.unknownf0 = 0;
                FUN_00c5a160(entry.unknown40);
            }
        }
    }
    lock60.unlock();
}
