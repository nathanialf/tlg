/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b08a8.h"

/* derived name: the complete destructor: the record at +0x140 deleted and
 * its pointer cleared, then the members released, last first, then the
 * base's destructor FUN_00ca38f0 runs as a tail call. FUN_008f4000, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016b08a8::~Object016b08a8()
{
    if (records140) {
        delete records140;
        records140 = 0;
    }
}
