/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016c7cb8.h"

/* derived name: the second name of every link slot 5 makes and takes out
 * (func_00c64800.cpp) */
extern Name D_59396f0;

/* slot 5 (FUN_00ab9510): each name at +0x30 that is not at +0x48 linked
 * under D_59396f0 in the object the reference at +0x28 holds (made with room
 * for 0x40 links when there is none), a name at both taken out of +0x48
 * instead; then the links of the names left at +0x48 taken out, and the
 * names at +0x30 copied to +0x48 */
// NONMATCHING: 9/154 in the module, 591 bytes against 543: the build tests the found index
// (`test esi, esi; js`) before removeSwap, where the base jumps from the search's `je` straight to
// the call, and the frame (sub rsp 0x18, the count's register) differs from there on
void Object016c7cb8::slot5()
{
    for (unsigned i = 0; i < names30.size(); ++i) {
        const int index = names48.find(names30.at(i));
        if (index >= 0) {
            names48.removeSwap(index);
            continue;
        }
        if (!held28.get())
            held28.set(FUN_00c63220(0x40));
        FUN_00c633b0(D_5938c40->links, D_59396f0, names30.at(i), held28);
    }
    for (unsigned i = 0; i < names48.size(); ++i)
        FUN_00c63970(D_5938c40->links, &D_59396f0, &names48.at(i), &held28);
    names48 = names30;
}
