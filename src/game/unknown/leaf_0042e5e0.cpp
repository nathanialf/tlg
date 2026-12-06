/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0042e5e0: equal in its probe (c1066/p42e.sh) but for the register pair of the entries1820 teardown loop: the base holds the array pointer in rdx and the index in ecx (`mov rdx, [r15+0x1820]; mov ecx, ebx` at 0x42ecc0), the compiled form the reverse; 1185/1193, same size. */
#include "tlg_game_object016a9a38.h"

/* FUN_0042e5e0, the complete destructor (tlg_game_object016a9a38.h): the
 * references at +0x350, +0x438 and +0x390 emptied by exchange, the objects
 * at +0x388, +0x380, +0x378 and +0x370 deleted, the references at +0x340
 * and +0x348 emptied by exchange; then the members released, the last
 * first, and Object016a9990's destructor (0x42ca10). FUN_0042f930, slot 1,
 * is the deleting one. */
Object016a9a38::~Object016a9a38()
{
    reference350.clear();
    reference438.clear();
    reference390.clear();
    delete object388;
    delete object380;
    delete object378;
    delete object370;
    reference340.clear();
    reference348.clear();
}
