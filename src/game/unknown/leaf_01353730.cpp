/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01353b30.h"

/* derived name: FUN_01353730, every field put back; the constructor
 * (FUN_013534f0) ends in a jump to it. The first point's x, y and z are
 * three integer stores (`mov dword [r14+0x10], 0`): copies of FLOAT_ZERO,
 * which the unit's InstCombine makes integer moves (a load only stored) and
 * the link folds; the float run from its w on is one SLP chain (`vmovups
 * [r14+0x1c], ymm0`, SLPVectorizer.cpp 3.7.1 isConsecutiveAccess needs one
 * pointer type, so the integer stores are not taken in) */
void Object016cae48::reset()
{
    flagc = false;
    vector10.set(FLOAT_ZERO, FLOAT_ZERO, FLOAT_ZERO, 1.0f);
    flag54 = false;
    word50 = 0;
    vector20.set(0.0f, 0.0f, 0.0f, 1.0f);
    vector30.set(0.0f, 0.0f, 0.0f, 1.0f);
    vector40.set(0.0f, 0.0f, 0.0f, 1.0f);
    vectors100[0].set(0.0f, 0.0f, 0.0f, 1.0f);
    vectors100[1].set(0.0f, 0.0f, 0.0f, 1.0f);
    block60.reset();
    blockb0.reset();
    FUN_01345750(held128.get());
    index120 = -1;
    held130.clear();
}
