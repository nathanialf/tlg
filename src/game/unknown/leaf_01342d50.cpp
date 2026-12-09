/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_visit00cb8490.h"

/* derived names: as FUN_0133f330 (leaf_0133f330.cpp): unless the float at
 * +0x19c of the object the pointer at 0x5938c40 holds is below 0.00001, hands
 * it by address to FUN_00422b60 for each entry of the list the pointer at
 * 0x57d3a90 holds (FUN_00cb8490),
 * under the recursive lock of the object at 0x5945a38. Its parameters, if
 * any, are not read; the list's entries are not traced. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x19c];
    float unknown19c; /* +0x19c */
};

struct List057d3a90;   /* derived name */
struct Object00422b60; /* derived name: the callback's object */

extern Object05938c40 *D_5938c40;
extern List057d3a90 *D_57d3a90;

int FUN_00422b60(Object00422b60 *self); /* derived name */
void FUN_00cb8490(List057d3a90 *list, int (*callback)(Object00422b60 *self),
                  const float *value); /* derived name */

void FUN_01342d50() /* derived name */
{
    if (D_5938c40->unknown19c < 0.00001f)
        return;
    VisitArgument00cb8490 argument;
    argument.number = D_5938c40->unknown19c;
    D_5945a38->lock201028.lock();
    FUN_00cb8490(D_57d3a90, FUN_00422b60, &argument.number);
    D_5945a38->lock201028.unlock();
}
