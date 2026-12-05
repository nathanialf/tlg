/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_links00c63970.h"

/* derived name: the class's name in the events' names ("GameObject.%s";
 * no file defines it yet) */
extern Name D_57d9b3c;

/* derived names: the class whose vtable is at 0x16aa8e0 (stored by
 * FUN_004f3ad0 FUN_004f3df0) as slot 27 sees it: the object at +0x28 whose
 * name the events carry, and the member at +0x120 they are posted with */
struct Object004fde80 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *unknown28; /* +0x28 */
    u8 unknown30[0xf0];
    AtomicRef0045c470<Object016b9108> unknown120; /* +0x120: the reference the events link */
};

/* derived names: slot 27 of the vtable at 0x16aa8e0's base, run first */
void FUN_00502bc0(Object004fde80 *self); /* derived name */

/* derived names: slot 27 of the vtable at 0x16aa8e0 (its pointer at
 * 0x16aa9c8): the base's slot 27 (FUN_00502bc0), then the events
 * "GameObject.%s.enterVolume" and "GameObject.%s.leaveVolume" posted with
 * the class's name. Class and method unknown. */
// NONMATCHING: 71 of 121 in the module, equal through the first event (FUN_00c633b0's body in
// the module, round 769B, keeps the name's index in ebx across the call as the base does); in
// the second the base rematerializes the stack guard's address after the text's name is made
// (`mov r13, [D_16d80c0]` at +0x152) where the build keeps it and spills the reference's
// address (frame 0x2038, base 0x2028). The two texts are locals of the function, the names
// temporaries
void FUN_004fde80(Object004fde80 *self) /* derived name */
{
    FUN_00502bc0(self);
    Dispatcher00c644d0 *events = D_5938c40->links;
    String01331840 enter;
    FUN_01331840(&enter, "GameObject.%s.enterVolume", D_17ac870[D_57d9b3c.index].string0);
    FUN_00c633b0(events, Name(enter), self->unknown28->name, self->unknown120);
    events = D_5938c40->links;
    String01331840 leave;
    FUN_01331840(&leave, "GameObject.%s.leaveVolume", D_17ac870[D_57d9b3c.index].string0);
    FUN_00c633b0(events, Name(leave), self->unknown28->name, self->unknown120);
}
