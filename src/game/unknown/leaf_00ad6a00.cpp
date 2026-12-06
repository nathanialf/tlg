/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3a88.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_counted007262a0.h"

void FUN_00c57220(Object016b9108 *object); /* derived name; not traced */

Object016b3a88::~Object016b3a88()
{
    FUN_00ad6b20();
    const int count = unknown238.size();
    for (int i = 0; i < count; ++i)
        if (unknown238[i].get())
            FUN_00c57220(unknown238[i].get());
    unknown238.clear(0);
}

extern const Type00503fb0 *D_581cb60; /* derived name: the entries' flagged type */

/* FUN_00ad77d0 (called by FUN_004673d0 on the object it creates): the
 * pointers at +0x250 cleared, +0x290 and +0x294 reset; then each of the
 * first seven entries of +0x238 that is there has, when it is of the type
 * D_581cb60 points to, bit 0 of its flags set where its pointer at +0x250 is
 * null and cleared where it is not (set only when it changes), and is handed
 * to FUN_00c55dd0 under this object. */
// NONMATCHING: mini (with func_00503fb0.cpp) 210 bytes against 267. Left: the base tests `this` for
// null after the clears (0xad7807) and keeps a second copy of the loop for a null object that only
// checks the seven entries and traps (ud2) on one that is there: an unswitched loop whose condition
// is not in this source; and it reads the pointer at +0x250 at the top of the body with a 64-bit
// index (`[r14+rbx*8+0x250]`), where this build sinks the read into the typed arm (shl/sar of i).
void Object016b3a88::FUN_00ad77d0()
{
    for (int i = 0; i < 7; ++i)
        unknown250[i] = 0;
    unknown290 = 0;
    unknown294 = -1;
    for (int i = 0; i < 7; ++i) {
        Object016b9108 *child = unknown238[i].get();
        if (!child)
            continue;
        const bool held = unknown250[i] != 0;
        if (child->isKindOf(D_581cb60)) {
            Counted007262a0 *flagged = static_cast<Counted007262a0 *>(child);
            const u32 flags = flagged->flags();
            const u32 wanted = held ? flags & ~1u : flags | 1u;
            if (wanted != flags)
                flagged->setFlags(wanted);
        }
        FUN_00c55dd0(static_cast<Object016b85e0 *>(child), this, 0);
    }
}
