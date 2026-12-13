/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b1d98.h"
#include "tlg_game_object016b6a28.h"
#include "tlg_game_object016b6ac8.h"

/* derived name: the object put in the list of its class under the holder's
 * recursive lock, the list taking a reference of its own (raised after the
 * lock is held, 0xa50af1); Object016b6ac8's creator FUN_00b56280 passes the
 * object it built (0xb564c0) */
void FUN_00a50a90(Member057c9390_78 *member, Object016b6ac8 *object)
{
    member->lock.lock();
    addReference(object);
    member->objectsf0.add(object);
    member->lock.unlock();
}

/* derived name: the same for an Object016b6a28, its creator FUN_00b55320
 * passing the object it built (0xb55489) */
void FUN_00a51240(Member057c9390_78 *member, Object016b6a28 *object)
{
    member->lock.lock();
    addReference(object);
    member->objects128.add(object);
    member->lock.unlock();
}

/* derived name: the same for an Object016b1d98, its creator FUN_00a2f660
 * passing the object it built (0xa2f7d3) */
void FUN_00a51450(Member057c9390_78 *member, Object016b1d98 *object)
{
    member->lock.lock();
    addReference(object);
    member->objects1d0.add(object);
    member->lock.unlock();
}
