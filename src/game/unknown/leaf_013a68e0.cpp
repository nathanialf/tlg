/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00d25a10.h"

/* derived names: slot 5 of the vtable at 0x16d1300 (its pointer at
 * 0x16d1338), one of the vtables whose slot 0 is the destructor of
 * Object013a6a50 (FUN_013a6a50): turns the index at +0x88 of the object the
 * pointer at 0x5938c40 holds to the other of its two views (1 - index), waits
 * while that view's state at +0x31ef8 is neither 0 nor 3 (counting the turns
 * in a volatile local, as FUN_013a6980 does), sets it to 1, hands the view to
 * FUN_00d26810 and then, with the pointer at +0xa8 of the same object, to
 * FUN_00d3b1c0 (a tail call). The object itself is not read. */
class Object013a6a50;     /* derived name */
struct Member05938c40_a8; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x58];
    Object00d25a10 *views[6]; /* +0x58: how many not traced */
    u32 current;              /* +0x88 */
    u8 unknown8c[0x1c];
    Member05938c40_a8 *unknowna8; /* +0xa8 */
};

extern Object05938c40 *D_5938c40;

void FUN_00d3b1c0(Member05938c40_a8 *member, Object00d25a10 *view); /* derived name */

void FUN_013a68e0(Object013a6a50 *) /* derived name */
{
    Object05938c40 *object = D_5938c40;
    object->current = 1 - object->current;
    Object00d25a10 *view = object->views[object->current];
    view->wait();
    view->state = 1;
    FUN_00d26810(view);
    FUN_00d3b1c0(D_5938c40->unknowna8, view);
}
