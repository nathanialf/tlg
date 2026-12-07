/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00b75570: 99/117 in the module; the residual is not worked. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object0139d240.h"
#include "tlg_game_subtitlesystem00b753d0.h"

/* derived names: the system the object at 0x58354b8 points to: its
 * request at +0xa0 and a flag at +0xc8 set when one is taken */
struct System00b75570 { /* derived name */
    u8 unknown0[0xa0];
    Object0139d240 *request; /* +0xa0 */
    u8 unknowna8[0x20];
    bool taken; /* +0xc8 */
};

extern System00b75570 *D_58354b8; /* derived name */

/* derived name: the subtitle system's (FUN_00b75750 hands it its line's
 * name): with no name the reference at +0x30 is emptied; else the request,
 * when it is held for that name and has an object, gives its object to the
 * reference, is emptied (FUN_0139d240) and the system marks it taken; the
 * answer is whether the reference was set */
bool FUN_00b75570(SubtitleSystem00b753d0 *owner, unsigned name) /* derived name */
{
    if (!name) {
        owner->unknown30.clear();
        return true;
    }
    Object0139d240 *request = D_58354b8->request;
    if (!request->unknown1c || request->name.index != name || !request->unknown20.get())
        return false;
    owner->unknown30.set(request->unknown20.get());
    FUN_0139d240(D_58354b8->request);
    D_58354b8->taken = true;
    return true;
}
