/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b6c98.h"

struct Target00ca2880; /* derived name: leaf_00ca2880.cpp */

int FUN_00c569b0(Target00ca2880 *target, int value); /* derived name */

/* derived names: slot 9 of the vtable at 0x16b6c98. With bit 0 of the int
 * at +0x68 and the int at +0x6c set, FUN_00b78360 runs on the object; then,
 * when there is a node, the node's two walks (FUN_00c56950, and
 * FUN_00c569b0 with 0), each under the world's read lock. */
void Object016b6c98::slot9()
{
    if ((unknown68 & 1) && unknown6c) {
        void *node = this->node;
        FUN_00b78360(this);
        if (node) {
            D_5938c40->world->lockRead();
            FUN_00c56950(static_cast<Object016b85e0 *>(node));
            D_5938c40->world->unlockRead();
            D_5938c40->world->lockRead();
            FUN_00c569b0(static_cast<Target00ca2880 *>(node), 0);
            D_5938c40->world->unlockRead();
        }
    }
}
