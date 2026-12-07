/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57c9b08;                     /* derived name: the "DebugGeometry" type */
extern AtomicRef0045c470<Object016b9108> D_57c9c80; /* func_00205d80.cpp */

/* derived name: the child added to the node under the world's write lock,
 * the node read before the lock is taken (`mov rbx, [0x57c9c80]` before
 * `call 0xd8f040`); the registry's lock lockWrite takes first is left held
 * for the caller to give back */
static inline void addLocked(Object016b9108 *node, Object016b9108 *child) /* derived name */
{
    D_5938c40->world->lockWrite();
    static_cast<Object016b85e0 *>(node)->addChild(child);
    D_5938c40->world->releaseWrite();
}

/* derived name: a "DebugGeometry" object made from the registry under the
 * empty name and added as a child of the parent (of the node at 0x57c9c80
 * when none), each arm under its own world write level (the two copies at
 * 0x20552a and 0x2055a1), the registry's lock given back once after them
 * (0x20560f); flag 0x10 set at +0x38 unless `flag`; the slot takes it.
 * Whether one was made. */
int FUN_002054d0(AtomicRef0045c470<Object016b9108> *slot, Object016b9108 *parent, int flag)
{
    Object016ba190 *made = static_cast<Object016ba190 *>(D_5945a38->object(Name(), D_57c9b08));
    if (made) {
        if (parent)
            addLocked(parent, made);
        else
            addLocked(D_57c9c80.get(), made);
        D_5945a38->lock201028.unlock();
        if (!flag)
            made->renderableFlags |= 0x10;
    }
    slot->set(made);
    return made != 0;
}
