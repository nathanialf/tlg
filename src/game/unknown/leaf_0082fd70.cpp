/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_tracking00830610.h"

/* FUN_0082fd70: the members made empty, then a new Object016c70d0 put in
 * the reference at +0x10 by exchange (0x82fea6: `lock cmpxchg [r15], r14`),
 * its count raised and the old object's dropped */
Object016aec40::Object016aec40()
{
    record.set(new Object016c70d0);
}

/* FUN_0082ff60: the array emptied with no room kept (clear(0)) and the
 * reference emptied by compare-and-swap; then the members, last first */
Object016aec40::~Object016aec40()
{
    components.clear(0);
    record.clear();
}
