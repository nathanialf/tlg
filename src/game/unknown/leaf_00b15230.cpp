/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b4ce0.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the body of the script function "Guide_CreateExplanation"
 * (FUN_00875960 hands it the guide and the state): the entry the first
 * argument's string names (interned as a copy; a null or empty string names
 * nothing) has its second piece named by the second argument's string, that
 * piece's offset taken from the settings at 0x5832910 and its name resolved
 * (FUN_00b1a200), then its first piece's offset taken from the settings */
void FUN_00b15230(Object016b4ce0 *self, lua_State *state) /* derived name */
{
    const char *string = 0;
    if (state->base < state->top)
        string = FUN_00db6b20(state, state->base, 0);
    const unsigned interned = Name::intern(string);
    Name name(interned);
    Entry016b4ce0 *entry = Entry016b4ce0::of(FUN_01390e90(self, name));
    const char *second = 0;
    if (state->base + 1 < state->top)
        second = FUN_00db6b20(state, state->base + 1, 0);
    const unsigned internedSecond = Name::intern(second);
    Name texture(internedSecond);
    entry->piece150.name = texture;
    const Settings05832910 *settings = static_cast<const Settings05832910 *>(D_5832910.get());
    const Place016b4ce0 secondOffset = {settings->offsetX54, settings->offsetY58};
    entry->piece150.part.setOffset(secondOffset);
    FUN_00b1a200(&entry->piece150);
    settings = static_cast<const Settings05832910 *>(D_5832910.get());
    const Place016b4ce0 offset = {settings->offsetX40, settings->offsetY48};
    entry->piece100.part.setOffset(offset);
}
