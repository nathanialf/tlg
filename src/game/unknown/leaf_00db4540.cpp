/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_lex.h"
#include "tlg_hks_string.h"
#include "tlg_game_scriptcode.h"

/* derived names: the script lexer as the function below reads it: the
 * state at +0x8 (Lexer00db37f0's) */
struct Lexer00db4540 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

/* derived name: the reserved words' names from token 0x400001 (defined in
 * leaf_00db37f0.cpp) */
extern const char *const D_16baf70[];

/* derived names: pushes the text of a token with its value, Lua's
 * luaX_token2str over a Token: a name or a string (0x400022, 0x400023)
 * its text; a number (0x40001f) pushed and made a string, the number
 * then removed; else as FUN_00db37f0: a single character "char(%u)" for a
 * control character, else the character; a reserved word its name, at
 * most 128 bytes of it copied and the 128th cleared */
void FUN_00db4540(Lexer00db4540 *lexer, const Token00d9eb40 *token) /* derived name */
{
    switch (token->token) {
    case 0x400022:
    case 0x400023:
        FUN_013aacc0(lexer->state, token->string->chars, strlen(token->string->chars));
        return;
    case 0x40001f:
        pushNumber(lexer->state, token->number);
        pushString(lexer->state, stringAtUnchecked(lexer->state, -1));
        hksi_lua_remove(lexer->state, -2);
        return;
    }
    char text[144];
    const int value = token->token;
    if (value < 0x400001) {
        const char c = char(value);
        if (_Getpctype()[u8(c)] & 0x80)
            FUN_00d95b60(text, sizeof(text), "char(%u)", token->token);
        else
            FUN_00d95b60(text, sizeof(text), "%c", c);
    } else {
        const char *name = D_16baf70[value - 0x400001];
        const size_t size = strlen(name) + 1;
        memcpy(text, name, size > 128 ? 128 : size);
        text[127] = 0;
    }
    FUN_013aacc0(lexer->state, text, strlen(text));
}
