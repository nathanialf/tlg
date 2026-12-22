/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_visit00cb8490.h"

/* derived names: as FUN_0133f330 (leaf_0133f330.cpp): hands the int at +0x1a8 of
 * the object the pointer at 0x5938c40 holds by address to FUN_00a2e930 for
 * each object of the type the pointer at 0x5827328 holds (FUN_00cb8490),
 * under the recursive lock of the object at 0x5945a38. Its parameters, if
 * any, are not read. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x19c];
    float unknown19c; /* +0x19c: FUN_0133f330's */
    u8 unknown1a0[0x8];
    int unknown1a8; /* +0x1a8 */
};

extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_5827328;

int FUN_00a2e930(Object016b9108 *object, void *argument); /* derived name */

void FUN_01331f60() /* derived name */
{
    VisitArgument00cb8490 argument;
    argument.whole = D_5938c40->unknown1a8;
    D_5945a38->lock201028.lock();
    FUN_00cb8490(D_5827328, FUN_00a2e930, &argument.whole);
    D_5945a38->lock201028.unlock();
}
