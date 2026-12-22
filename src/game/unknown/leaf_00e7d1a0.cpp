/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016ba888.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the script C function FUN_00e7d5a0 registers (lea at
 * 0xe7da43, through FUN_00dd6ba0) under the script name
 * "SoundSetCurrentListener": with at least one argument, the listener at
 * +0x160 of the record at +0x100 of the object the pointer at 0x5938c40
 * holds becomes the object the first argument's string names (interned
 * as a copy: the last argument of FUN_013baad0 0), of the type D_5949500
 * points to (usable by this thread), or null; returns 0 (no results). A
 * null or empty string names nothing. The C function's own name is unknown;
 * the classes are not traced. */
struct Sound00e7d1a0 { /* derived name */
    u8 unknown0[0x160];
    Object016ba888 *listener; /* +0x160 */
};

struct Game00e7d1a0 { /* derived name */
    u8 unknown0[0x100];
    Sound00e7d1a0 *sound; /* +0x100 */
};

extern Game00e7d1a0 *D_5938c40;
extern Type00503fb0 *D_5949500; /* derived name: the listener's type */

// NONMATCHING: 343 bytes against 374 in a mini with func_00503fb0.cpp (round 2116S, one compile): with
// the listener found by its own class the object is moved before each of the walk's compares (`mov
// rcx, r12` twice) as in the base. Left: the base tests the name's index again before the release
// where the walk ends (`test r14d, r14d` at 0xe7d2a9) and keeps the flags word in r13d; the build
// folds that test, the lookup standing under `name.index != 0` in this unit, and spills the word
int FUN_00e7d1a0(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count > 0) {
        const char *string = 0;
        if (state->base < state->top)
            string = FUN_00db6b20(state, state->base, 0);
        const unsigned interned = Name::intern(string);
        Name name(interned);
        Sound00e7d1a0 *sound = D_5938c40->sound;
        if (name.index != 0)
            sound->listener = findNamed<Object016ba888>(name, D_5949500);
        else
            sound->listener = 0;
    }
    return 0;
}
