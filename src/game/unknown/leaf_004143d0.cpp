/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_004143d0: in its probe (c1072/p414.sh) the same blocks in the same order, 544/1532, 32 bytes long: register allocation and spill slots only (the address of +0x340 kept at [rbp-0x40] where the base has [rbp-0x38], r15 for r13 from the release of +0x770 on). */
#include "tlg_game_object016a9838.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* FUN_004143d0, the complete destructor (tlg_game_object016a9838.h): the
 * entries emptied (FUN_00415bb0), the nodes at +0x2a8, +0x2a0, +0x340,
 * +0x2b8, +0x760, +0x360, +0x758, +0x368 and +0x378 each handed to
 * FUN_00c57220 and emptied by exchange, the references at +0x3a0 and +0x30
 * emptied by exchange; then the members released, the last first, and
 * Object016b9108's destructor. FUN_00415d30, slot 1, is the deleting one. */
Object016a9838::~Object016a9838()
{
    clearEntries();
    if (Object016b85e0 *node = node2a8.get()) {
        FUN_00c57220(node);
        node2a8.clear();
    }
    if (Object016b85e0 *node = node2a0.get()) {
        FUN_00c57220(node);
        node2a0.clear();
    }
    if (Object016b85e0 *node = node340.get()) {
        FUN_00c57220(node);
        node340.clear();
    }
    if (Object016b85e0 *node = node2b8.get()) {
        FUN_00c57220(node);
        node2b8.clear();
    }
    if (Object016b85e0 *node = node760.get()) {
        FUN_00c57220(node);
        node760.clear();
    }
    if (Object016b85e0 *node = node360.get()) {
        FUN_00c57220(node);
        node360.clear();
    }
    if (Object016b85e0 *node = node758.get()) {
        FUN_00c57220(node);
        node758.clear();
    }
    if (Object016b85e0 *node = node368.get()) {
        FUN_00c57220(node);
        node368.clear();
    }
    if (Object016b85e0 *node = node378.get()) {
        FUN_00c57220(node);
        node378.clear();
    }
    reference3a0.clear();
    reference30.clear();
}
