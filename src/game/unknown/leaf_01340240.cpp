/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_visit00cb8490.h"

/* derived names: as FUN_0133f330 (leaf_0133f330.cpp): unless the float at
 * +0x19c of the object the pointer at 0x5938c40 holds is below 0.00001, hands
 * it by address to FUN_00367980 for each object of the type the pointer at
 * 0x57cf4c0 holds (FUN_00cb8490),
 * under the recursive lock of the object at 0x5945a38. Its parameters, if
 * any, are not read. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x19c];
    float unknown19c; /* +0x19c */
};

extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_57cf4c0;

int FUN_00367980(Object016b9108 *object, void *argument); /* derived name */

void FUN_01340240() /* derived name */
{
    if (D_5938c40->unknown19c < 0.00001f)
        return;
    VisitArgument00cb8490 argument;
    argument.number = D_5938c40->unknown19c;
    D_5945a38->lock201028.lock();
    FUN_00cb8490(D_57cf4c0, FUN_00367980, &argument.number);
    D_5945a38->lock201028.unlock();
}
