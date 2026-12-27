/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the script's Guide_SetIgnoreFade(keycode, isIgnore)
 * (FUN_00875780 hands it the frame): the name the first argument's string
 * names (interned as a copy: the last argument of FUN_013baad0 0; a null or
 * empty string names nothing) is ignored by the fade when the second
 * argument is true: added to the names at +0xd8 unless it is there already,
 * and every copy of it taken out of the names at +0xc0, last first, compared
 * by their strings (+0xb8 cleared once none are left); when it is false the
 * name is taken out of the names at +0xd8. The removals are the array's
 * removeSwap, out of line (FUN_002db3e0). */
void Object016b4ce0::setIgnoreFade(lua_State *state)
{
    const char *string = 0;
    if (state->base < state->top)
        string = FUN_00db6b20(state, state->base, 0);
    const unsigned interned = Name::intern(string);
    Name name(interned);
    const int ignore = truthOfArgument(state, 2);
    const int index = fadeB8.ignored.indexOf(name);
    if (ignore) {
        if (index < 0) {
            fadeB8.ignored.push(name);
            const int count = fadeB8.names.size();
            if (count > 0) {
                for (s64 i = count; i > 0; --i)
                    if (fadeB8.names.begin()[i - 1].string() == name.string())
                        fadeB8.names.removeSwap(i - 1);
                if (fadeB8.names.size() == 0)
                    fadeB8.active = 0;
            }
        }
    } else if (index >= 0) {
        fadeB8.ignored.removeSwap(index);
    }
}
