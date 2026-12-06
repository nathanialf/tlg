/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_007253f0.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5816ca0;

/* derived names: one of the 60 entries of the list below, 0x50 bytes:
 * three points, cleared fields and a name released by the reset */
struct Entry01368950 { /* derived name */
    Value004af700 point0;
    Value004af700 point10;
    Value004af700 point20;
    u64 unknown30;
    u64 unknown38;
    u64 unknown40;
    Name name48; /* +0x48: the constructor 0x704230 clears each one's index */
};

/* derived names: the list at +0x9360 of the object whose vtable is at
 * 0x16b4ac0 (`lea rdi, [r15 + 0x9360]` before the calls at 0x70c63e in
 * its constructor and at 0x723ed2 in FUN_007204d0): 60 entries and their
 * count at +0x12c0 */
struct List01368950 { /* derived name */
    Entry01368950 entries[60];
    unsigned count; /* +0x12c0 */

    void reset(); /* derived name */
};

/* derived name: every entry's points the w axis, the rest cleared, its
 * name released; then the count */
void List01368950::reset()
{
    for (int i = 0; i < 60; ++i) {
        Entry01368950 &entry = entries[i];
        entry.point0.set(D_5816ca0);
        entry.point10.set(D_5816ca0);
        entry.point20.set(D_5816ca0);
        entry.unknown30 = 0;
        entry.unknown38 = 0;
        entry.unknown40 = 0;
        entry.name48.release();
    }
    count = 0;
}
