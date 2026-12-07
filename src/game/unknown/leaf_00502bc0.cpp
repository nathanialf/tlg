/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object016aaa40.h"

extern Type00503fb0 *D_581b510; /* derived name */

/* derived name: slot 27 (the classes over this one begin theirs with it):
 * slot 28 called through the vtable, a new holder of 0x400 links put in the
 * reference at +0x120, then for each component of the object's node (+0x28)
 * of the type D_581b510 points to, the events
 * "GameObject.<component's name>.enterVolume" and "...leaveVolume" linked
 * with the node's name and the reference (the components are GameObjectExt:
 * the name read is its "Type" at +0x54) */
void Object016aaa40::slot27()
{
    FUN_00502f90();
    held120.set(FUN_00c63220(0x400));
    unsigned next = 0;
    for (GameObjectExt *component = static_cast<GameObjectExt *>(
             static_cast<Object016b85e0 *>(unknown28)->nextComponent(D_581b510, next));
         component; component = static_cast<GameObjectExt *>(
                        static_cast<Object016b85e0 *>(unknown28)->nextComponent(D_581b510, next))) {
        Dispatcher00c644d0 *events = D_5938c40->links;
        String01331840 enter;
        FUN_01331840(&enter, "GameObject.%s.enterVolume", D_17ac870[component->name.index].string0);
        FUN_00c633b0(events, Name(enter), static_cast<Object016b85e0 *>(unknown28)->name, held120);
        events = D_5938c40->links;
        String01331840 leave;
        FUN_01331840(&leave, "GameObject.%s.leaveVolume", D_17ac870[component->name.index].string0);
        FUN_00c633b0(events, Name(leave), static_cast<Object016b85e0 *>(unknown28)->name, held120);
    }
}
