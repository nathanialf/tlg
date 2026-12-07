/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_type.h"

/* derived names: the registry's destructor (FUN_00c4fdb0 deletes the
 * object D_5945a38 holds and clears the pointer): the heading of a dump of
 * the objects still held, then the types by name emptied under the lock
 * and the lock's mutex destroyed. The members' destructors follow (the
 * second array of references, `released`, the lock), then the table's. */
Object05945a38::~Object05945a38()
{
    debugOutput().write(0, "Dumping list of unreleased objects\n", 35);
    lock201028.lock();
    clear();
    lock201028.unlock();
    lock201028.destroy();
}
