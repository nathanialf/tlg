/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_value004af700.h"
#include "tlg_game_value007266b0.h"

/* derived name: the w axis of func_007253f0.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5816ca0;

typedef RefArray0134f620<Value007266b0> Values013665e0; /* derived name */

/* derived names: a record reset by FUN_013665e0: a state, two arrays of
 * counted references, sixteen points and two words; their uses not traced.
 * It is the member at +0x1330 of Object016ac7c8 (0x704b14, 0x71b2c7), whose
 * functions read the points one by one, each its own field: +0x40 and +0x50
 * at 0x71fb6e, +0x70 to +0xa0 at 0x721a94, +0x90 and +0xb0 at 0x762b34,
 * +0xd0 and +0xe0 at 0x71fd57, +0x130 at 0x74cc9d */
struct Record013665e0 {
    int state0;            /* +0x0 */
    Values013665e0 list8;  /* +0x8 */
    Values013665e0 list20; /* +0x20 */
    u8 unknown38[0x8];
    Value004af700 point40;  /* +0x40 */
    Value004af700 point50;  /* +0x50 */
    Value004af700 point60;  /* +0x60 */
    Value004af700 point70;  /* +0x70 */
    Value004af700 point80;  /* +0x80 */
    Value004af700 point90;  /* +0x90 */
    Value004af700 pointa0;  /* +0xa0 */
    Value004af700 pointb0;  /* +0xb0 */
    Value004af700 pointc0;  /* +0xc0 */
    Value004af700 pointd0;  /* +0xd0 */
    Value004af700 pointe0;  /* +0xe0 */
    Value004af700 pointf0;  /* +0xf0 */
    Value004af700 point100; /* +0x100 */
    Value004af700 point110; /* +0x110 */
    void *unknown120;       /* +0x120 */
    u8 unknown128[0x8];
    Value004af700 point130; /* +0x130 */
    Value004af700 point140; /* +0x140 */
    int unknown150;         /* +0x150 */

    void reset(); /* derived name */
};

/* derived name: the record emptied, its points the w axis */
void Record013665e0::reset()
{
    state0 = 0;
    list8.clear();
    list20.clear();
    point40.set(D_5816ca0);
    point50.set(D_5816ca0);
    point60.set(D_5816ca0);
    point70.set(D_5816ca0);
    point80.set(D_5816ca0);
    point90.set(D_5816ca0);
    pointa0.set(D_5816ca0);
    pointb0.set(D_5816ca0);
    pointc0.set(D_5816ca0);
    pointd0.set(D_5816ca0);
    pointe0.set(D_5816ca0);
    pointf0.set(D_5816ca0);
    point100.set(D_5816ca0);
    point110.set(D_5816ca0);
    unknown120 = 0;
    point130.set(D_5816ca0);
    point140.set(D_5816ca0);
    unknown150 = 0;
}
