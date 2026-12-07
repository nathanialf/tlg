/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"

/* Lua's luaX_lexerror (leaf_00db3930.cpp) */
void FUN_00db3930(Lookup00db4090 *self, const char *message, const Token016bb0c0 *token);

/* derived names: slot 3 of the vtable at 0x16bc108 (its pointer at
 * 0x16bc130): a syntax error at the current token (slot 8), passed on to
 * FUN_00db3930 as a tail call (Lua's luaX_syntaxerror) */
void FUN_013c8400(Lookup00db4090 *self, const char *message) /* derived name */
{
    FUN_00db3930(self, message, self->slot8());
}
