/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00398d90: equal in its probe (c1072/p398.sh) but for registers, 1488/1512, same size: the two element loops of +0x3a10 and +0x39f8 hold the array in rcx and the name in edx where the base has rdx and ecx (`mov rdx, [r13+0x3a10]` at 0x3992d0, the residual of FUN_0042e5e0), and the records at +0x8a0 walked from r12 against r14 with the count's store after both addresses (base: `lea r14, [r13+0x34a0]; mov dword [r13+0x34a0], 0; lea r12, [r13+0x8a0]` at 0x3996de). */
#include "tlg_game_object016a8e30.h"

/* FUN_00398d90, the complete destructor (tlg_game_object016a8e30.h): the
 * records at +0x3558 deleted and the pointer cleared, then the members
 * released, the last first, and Object016b9108's destructor. FUN_0039a4c0,
 * slot 1, is the deleting one. */
Object016a8e30::~Object016a8e30()
{
    if (records3558) {
        delete[] records3558;
        records3558 = 0;
    }
}
