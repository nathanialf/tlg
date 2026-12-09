/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_visit00cb8490.h"
#include "tlg_types.h"

/* derived names: slot 5 of the vtable at 0x16c6970 (Object016c6970,
 * tlg_game_object016c81c0.h; written as FUN_0133f330 is, without the object,
 * which it does not read): unless the float at +0x19c of the object the
 * pointer at 0x5938c40 holds is below 0.00001, hands it by address to
 * FUN_0080fb80 for each entry of the list the pointer at 0x581abf8 holds
 * (FUN_00cb8490). No lock here, unlike FUN_0133f330. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x19c];
    float unknown19c; /* +0x19c */
};

struct List0581abf8;   /* derived name */
struct Object0080fb80; /* derived name: the callback's object */

extern Object05938c40 *D_5938c40;
extern List0581abf8 *D_581abf8;

int FUN_0080fb80(Object0080fb80 *entry, const float *value); /* derived name */
void FUN_00cb8490(List0581abf8 *list, int (*callback)(Object0080fb80 *entry, const float *value),
                  const float *value); /* derived name */

void FUN_0133fac0() /* derived name */
{
    if (D_5938c40->unknown19c < 0.00001f)
        return;
    VisitArgument00cb8490 argument;
    argument.number = D_5938c40->unknown19c;
    FUN_00cb8490(D_581abf8, FUN_0080fb80, &argument.number);
}
