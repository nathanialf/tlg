/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_hks.h"
#include "tlg_hks_memory.h"
#include "tlg_hks_string.h"

extern const char D_15bad77[10]; /* "%s:%d: %s" */
extern const char D_15bad81[8];  /* " near '" */
extern const char D_14cb420[2];  /* "'" */

/* derived name: a chunk's name written for a message (Lua's luaO_chunkid;
 * the body is not written) */
void FUN_00db3a90(char *buffer, const char *source);

/* derived name: pushes a formatted string (Lua's luaO_pushfstring; the
 * body is not written) */
const char *FUN_00d96630(lua_State *s, const char *format, ...);

/* derived names: the local record the chunk's name is written into: the
 * source name at +0x20, the written name from +0x40 (its address is what
 * FUN_00db3a90 is given, so the whole record stays in the frame with the
 * store of the source); 0x248 bytes, the size the frame gives (0x40 below
 * the stack guard's slot to the frame's floor); the rest is not traced */
struct ChunkId00db3930 {
    u8 unknown0[0x20];
    const char *source; /* +0x20 */
    u8 unknown28[0x18];
    char buffer[0x208]; /* +0x40 */
};

/* derived names: a syntax error of a source (Lua's luaX_lexerror, the
 * shared body of slots 2 and 3 of the vtable at 0x16bc108): room for four
 * values, the message "chunk:line: message" pushed, " near '" with the
 * token's text and a closing quote joined to it when there is a token,
 * then the error raised (FUN_00db3c80 with -4) */
void FUN_00db3930(Lookup00db4090 *self, const char *message, const Token016bb0c0 *token)
{
    hksi_lua_checkstack(self->state, 4);
    ChunkId00db3930 id;
    id.source = self->chunkName()->data;
    FUN_00db3a90(id.buffer, id.source);
    FUN_00d96630(self->state, D_15bad77, id.buffer, self->slot4(), message);
    if (token->type > 0) {
        FUN_013aacc0(self->state, D_15bad81, 7);
        self->pushTokenText(token);
        FUN_013aacc0(self->state, D_14cb420, 1);
        FUN_00d94bc0(self->state, 4);
    }
    FUN_00db3c80(self->state, -4);
}
