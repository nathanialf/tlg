/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01353b30.h"

/* derived name: FUN_01353730, every field put back, the float stores
 * merging only with float stores (the integer words at +0x10 three stores,
 * the matrix and the vector after it one run from +0x1c: `vmovups
 * [r14+0x1c], ymm0`); the constructor (FUN_013534f0) ends in a jump to it */
void Object016cae48::reset()
{
    flagc = false;
    words10[0] = 0;
    words10[1] = 0;
    words10[2] = 0;
    flag54 = false;
    word50 = 0;
    matrix1c[0][0] = 1.0f;
    matrix1c[0][1] = 0.0f;
    matrix1c[0][2] = 0.0f;
    matrix1c[1][0] = 0.0f;
    matrix1c[1][1] = 1.0f;
    matrix1c[1][2] = 0.0f;
    matrix1c[2][0] = 0.0f;
    matrix1c[2][1] = 0.0f;
    matrix1c[2][2] = 1.0f;
    vector40.set(0.0f, 0.0f, 0.0f, 1.0f);
    vectors100[0].set(0.0f, 0.0f, 0.0f, 1.0f);
    vectors100[1].set(0.0f, 0.0f, 0.0f, 1.0f);
    block60.reset();
    blockb0.reset();
    FUN_01345750(held128.get());
    index120 = -1;
    held130.clear();
}
