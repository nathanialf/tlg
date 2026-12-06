/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_value004af700.h"
#include "tlg_game_value007266b0.h"

/* derived name: the w axis of func_007253f0.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5816ca0;

typedef Array05943280<Ref00503fb0<Value007266b0>> Values013665e0; /* derived name */

/* derived names: a record reset by FUN_013665e0: a state, two arrays of
 * counted references, sixteen points and two words; their uses not traced */
struct Record013665e0 {
    int state0;            /* +0x0 */
    Values013665e0 list8;  /* +0x8 */
    Values013665e0 list20; /* +0x20 */
    u8 unknown38[0x8];
    Value004af700 points40[14]; /* +0x40 */
    void *unknown120;           /* +0x120 */
    u8 unknown128[0x8];
    Value004af700 point130; /* +0x130 */
    Value004af700 point140; /* +0x140 */
    int unknown150;         /* +0x150 */

    void reset(); /* derived name */
};

// NONMATCHING: 180 instructions against the base's 144 after 1 compile: the two arrays' clear()
// (FUN_007266b0, inline in tlg_game_array.h, cost 320 against the hint's 325) is inlined here where
// the base calls it at both sites; the points and the words are the base's.
/* derived name: the record emptied, its points the w axis */
void Record013665e0::reset()
{
    state0 = 0;
    list8.clear();
    list20.clear();
    for (int i = 0; i < 14; ++i)
        points40[i].set(D_5816ca0);
    unknown120 = 0;
    point130.set(D_5816ca0);
    point140.set(D_5816ca0);
    unknown150 = 0;
}
