/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016a8618.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name: leaf_00c57120.cpp */

/* 0x326200: the hanging tail let go while it is made: each node takes its
 * body out under the world's write lock (slot 6) and is handed to
 * FUN_00c57220, then the three arrays are emptied */
// NONMATCHING: the constraints are emptied through the shared clear(unsigned) here, where the base
// has the emptying in line (0x326321 on). With the array's own clear() it is in line, 116/137, 618
// bytes, the index and the count's address in each other's registers (rbx and r13), but the copy is
// then shared with FUN_0076c070, a row, which the link makes call it. Everything before it is the
// base's.
void Object016a8618::FUN_00326200()
{
    if (!active)
        return;
    for (unsigned i = 0; i < nodes.size(); ++i) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(nodes.at(i).get());
        RigidBodyExt *body = bodies.at(i);
        D_5938c40->world->lockWrite();
        node->removeChild(body);
        D_5938c40->world->unlockWrite();
        FUN_00c57220(static_cast<Object016b85e0 *>(nodes.at(i).get()));
    }
    bodies.clear();
    nodes.clear(0);
    constraints.Array05943280<Ref00503fb0<Object016b9108>>::clear(0);
    active = 0;
}
