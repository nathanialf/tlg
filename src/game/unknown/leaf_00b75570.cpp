/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00b75570: 99/117 in the module; the residual is not worked. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object0139d240.h"

/* derived names: the system the object at 0x58354b8 points to: its
 * request at +0xa0 and a flag at +0xc8 set when one is taken */
struct System00b75570 { /* derived name */
    u8 unknown0[0xa0];
    Object0139d240 *request; /* +0xa0 */
    u8 unknowna8[0x20];
    bool taken; /* +0xc8 */
};

extern System00b75570 *D_58354b8; /* derived name */

/* derived names: the caller's object: a counted reference another thread
 * may replace at +0x30; the class is not traced */
struct Owner00b75570 { /* derived name */
    u8 unknown0[0x30];
    AtomicRef0045c470<Object016b9108> held; /* +0x30 */
};

/* derived name: with no name the reference is emptied; else the request,
 * when it is held for that name and has an object, gives its object to the
 * reference, is emptied (FUN_0139d240) and the system marks it taken; the
 * answer is whether the reference was set */
bool FUN_00b75570(Owner00b75570 *owner, unsigned name) /* derived name */
{
    if (!name) {
        owner->held.clear();
        return true;
    }
    Object0139d240 *request = D_58354b8->request;
    if (!request->unknown1c || request->name.index != name || !request->unknown20.get())
        return false;
    owner->held.set(request->unknown20.get());
    FUN_0139d240(D_58354b8->request);
    D_58354b8->taken = true;
    return true;
}
