/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* hksi_bufferToStack (the name from its assertion message): the buffer's
 * text pushed onto the stack as one more piece; first, with more than one
 * piece there already, the top pieces joined while the stack holds ten or
 * more of them or the piece below is shorter than those above it (Lua's
 * adjuststack); the buffer emptied */
void FUN_00ddb460(luaL_Buffer *buffer)
{
    if (!(buffer != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbc82651, "buffer", "hksi_bufferToStack",
               "Parameter 'buffer' must be a valid luaL_Buffer pointer", HKS_VM_AUX_FILE, 45);
        __builtin_trap();
    }
    if (buffer->lvl > 1) {
        lua_State *L = buffer->L;
        int toget = 1;
        size_t toplen = hksi_lua_objlen(L, -1);
        do {
            const size_t l = hksi_lua_objlen(L, -(toget + 1));
            if (buffer->lvl - toget + 1 >= 10 || toplen > l) {
                toplen += l;
                toget++;
            } else {
                break;
            }
        } while (toget < buffer->lvl);
        FUN_00d94bc0(L, toget);
        buffer->lvl = buffer->lvl - toget + 1;
    }
    FUN_013aacc0(buffer->L, buffer->buffer, buffer->p - buffer->buffer);
    buffer->lvl++;
    buffer->p = buffer->buffer;
}
