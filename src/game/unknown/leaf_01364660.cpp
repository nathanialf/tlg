/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0136a700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

// NONMATCHING: 85/106: the base stores the pairs at +0x64 and +0x6c as two 8-byte stores with +0x90 between them;
// the build joins the two pairs into one 16-byte store (DAGCombiner's MergeConsecutiveStores, the point's load ending
// the run). Neither field order nor int pairs keep them apart; the types of +0x64..+0x70 are the open question.
/* derived name: the record emptied, its points the w axis and its pairs set */
void Record01364660::reset()
{
    unknown0 = 0;
    unknown8 = 0;
    unknown10 = 0;
    point20.set(D_5814c80);
    point30.set(D_5814c80);
    point40.set(D_5814c80);
    unknown50 = 0;
    held58.clear();
    name60.release();
    pair64 = Pair01364660(-1, -1);
    pair6c = Pair01364660(-1, 0);
    point80.set(D_5814c80);
    pair94 = Pair01364660(0, -1);
    pair9c = Pair01364660(0, 0);
    unknown90 = 0;
}
