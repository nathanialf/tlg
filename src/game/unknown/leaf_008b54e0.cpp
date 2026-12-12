/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aff88.h"

/* the bases (+0x38's list link cleared before the vptr store, 0x8b524c),
 * then the members in order: +0x48 and +0x5c to +0xb7 cleared (0x8b5258;
 * 0x8b5267 to 0x8b5274), +0x50 -1, +0x54 and +0x58 left as they are, then
 * the arrays, each with the calling thread's heap (0x8b5279 on) */
Object016aff88::Object016aff88(const Name &name)
    : Object01343880(name), need_initialize(0), initialized(0), activated(-1), unknown5c(0),
      sync_msext(0), unknown64(0), unknown68(0), object_id(0), unknown8c(0), delay_frame(0)
{
}

/* derived name: the complete destructor: FUN_008b6370 called with the
 * object and need_initialize (+0x48) cleared, then the members released, last
 * first, then the root's destructor in line (its two names). FUN_008b5d80
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016aff88::~Object016aff88()
{
    FUN_008b6370();
    need_initialize = 0;
}
