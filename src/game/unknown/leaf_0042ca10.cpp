/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9990.h"

/* derived name: the complete destructor: the references at +0xb8 and +0xc0
 * emptied, the blocks at +0xc8 and +0xd0 released (through FUN_00ebf3f0) and cleared when held,
 * the pool closed when there is one and the reference emptied either way,
 * then the members released, last first, and the root's destructor in line.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
// NONMATCHING: 1737 bytes as the base, every instruction equal but the
// pool reference's own destructor at +0x108 (0x42ccf4 to 0x42cd6f): the base
// loads the pointer into rcx and copies it to r13 only on the arms that call
// (`mov r13, rcx` at 0x42cd20), the build keeps it in r15 throughout (a
// register allocation split, one live range).
Object016a9990::~Object016a9990()
{
    referenceb8.clear();
    referencec0.clear();
    if (blockc8) {
        FUN_00ebf3f0(blockc8);
        blockc8 = 0;
    }
    if (blockd0) {
        FUN_00ebf3f0(blockd0);
        blockd0 = 0;
    }
    pool108.closeAndClear();
}
