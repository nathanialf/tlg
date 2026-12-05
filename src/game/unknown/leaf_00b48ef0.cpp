/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6260.h"

/* the two names the constructor links the reference at +0x28 under
 * (func_00a04340.cpp) */
extern Name D_5826494; /* derived name */
extern Name D_5826498; /* derived name */

/* derived name: the complete destructor: the reference at +0x28 unlinked
 * under the constructor's two names, each with an empty second name (a zero
 * stored to its own slot before each call), then emptied by
 * compare-and-swap; then the members go, last first. FUN_00b492c0, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
// NONMATCHING: the two empty names: the base drops no reference after either call (the
// callee's readonly arguments, inferable once FUN_00c63970's body is in the module, as
// leaf_004eadf0.cpp's FUN_00c633b0); here each local's release is emitted (frame 0x28, base 0x18)
Object016b6260::~Object016b6260()
{
    Name none;
    FUN_00c63970(D_59396d0, &D_5826494, &none, &held28);
    Name none2;
    FUN_00c63970(D_59396d0, &D_5826498, &none2, &held28);
    held28.clear();
}
