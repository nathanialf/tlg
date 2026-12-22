/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_visit00cb8490.h"

/* derived names: unless the float at +0x19c of the object the pointer at
 * 0x5938c40 holds is below 0.00001, hands it by address to FUN_0082fbe0 for
 * each object of the type the pointer at 0x581c720 holds (TimerExt; FUN_00cb8490),
 * under the recursive lock of the object at 0x5945a38 (one of four such
 * functions: FUN_0133f330, FUN_01340240, FUN_01340310, FUN_01342d50). Its
 * parameters, if any, are not read. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x19c];
    float unknown19c; /* +0x19c */
};

extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_581c720;

int FUN_0082fbe0(Object016b9108 *object, void *argument); /* derived name */

void FUN_0133f330() /* derived name */
{
    if (D_5938c40->unknown19c < 0.00001f)
        return;
    VisitArgument00cb8490 argument;
    argument.number = D_5938c40->unknown19c;
    D_5945a38->lock201028.lock();
    FUN_00cb8490(D_581c720, FUN_0082fbe0, &argument.number);
    D_5945a38->lock201028.unlock();
}
