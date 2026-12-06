/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* FUN_00634720 and FUN_00635fb0 are equal in the module, not in this unit alone: the destructor keeps the 1,024 buckets' clear() (FUN_0135fae0) out of line only while FUN_00635fb0's tail call is a second caller of it (alone it inlines it, 4235 bytes for 3784), and FUN_00635fb0's component search inlines isKindOf (func_00503fb0.cpp) and the thread flag's access is relaxed only in the link (c1078/p634.sh: 341 and 891 instructions equal). */
#include "tlg_game_log.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_gamecamera.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_581b510; /* derived name */

extern const char D_158aad5[]; /* "GameCamera(%s)::Term\n" */

/* FUN_00634720, the complete destructor (tlg_game_gamecamera.h):
 * FUN_00635fb0, then the log line with the object's name; then the members
 * released, the last first, and Object016c7d08's destructor (0xafd410).
 * FUN_006355f0, slot 1, is the deleting one. */
GameCamera::~GameCamera()
{
    FUN_00635fb0();
    FUN_00c831d0(this, D_158aad5, D_17ac870[name.index].string0);
}

/* FUN_00635fb0: the node at +0x98 of the cameras' record gives up its
 * component of the type D_581b510 points to (found under the node's reader
 * lock, `lock dec dword ptr [r15 + 0x30]` folded) under the world's write
 * lock; then seven references emptied by compare-and-swap and the 1,024
 * buckets cleared (`jmp 0x135fae0`). */
void GameCamera::FUN_00635fb0()
{
    Object016b85e0 *node = cameras28->node98;
    if (node) {
        Component00503fb0 *component = node->component(D_581b510);
        D_5938c40->world->lockWrite();
        node->removeChild(component);
        D_5938c40->world->unlockWrite();
    }
    reference22e0.clear();
    reference78.clear();
    reference80.clear();
    reference88.clear();
    reference90.clear();
    reference98.clear();
    referencea0.clear();
    tableb8.clear();
}
