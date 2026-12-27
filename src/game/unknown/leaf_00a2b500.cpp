/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1d00.h"
#include "tlg_game_scopedlock059458a4.h"

/* derived name: slot 5 of the vtable at 0x16b1d00 (FUN_00a2b500): a group of
 * conditions. Under the group's lock the input is handed to every condition
 * and the group's own state is worked out of theirs: the first that settles
 * the answer ends the walk. Nothing is done while bit 1 of +0x28 is set, nor
 * for the input it had before, unless another owner asks. */
// NONMATCHING: 628 of 628 bytes, 135 of 161 instructions: the object stands in r15 and the input in
// r14, the other way round in the base (from 0xa2b51f on, 24 lines); the other two are the linker's
// form of the thread-local address.
void Object016b1d00::slot5(int active, const Object016b9108 *owner) /* derived name */
{
    if (unknown28 & 2)
        return;
    ScopedLock059458a4 held(lock30);
    if (unknown3c && this->owner != owner) {
        this->owner = owner;
        state = 0;
        time = 0.0f;
    } else if (unknown2c == active) {
        return;
    }
    unknown2c = active;
    unknown3c = 0;
    const unsigned count = record50.size();
    for (unsigned i = 0; i < count; ++i) {
        static_cast<Object016c7c78 *>(record50.at(i).get())->slot5(active, owner);
        unknown3c |= static_cast<Object016c7c78 *>(record50.at(i).get())->getUnknown3c();
        const int on = static_cast<Object016c7c78 *>(record50.at(i).get())->getState();
        switch (unknown68) {
        case 0:
            if (!on) {
                update(0, owner);
                return;
            }
            break;
        case 1:
            if (on) {
                update(1, owner);
                return;
            }
            break;
        case 2:
            if (on) {
                update(0, owner);
                return;
            }
            break;
        case 3:
            if (!on) {
                update(1, owner);
                return;
            }
            break;
        }
    }
    switch (unknown68) {
    case 0:
        update(1, owner);
        break;
    case 1:
        update(0, owner);
        break;
    case 2:
        update(1, owner);
        break;
    case 3:
        update(0, owner);
        break;
    }
}
