/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* hksi_luaL_checklstring's out-of-line copy (leaf_00dd3730.cpp) */
const char *FUN_00dd3730(lua_State *s, int argument, size_t *length);

/* derived name: Lua's g_write, the io library's: the arguments from `first`
 * to `last` written to the file as strings, its error flag cleared first;
 * true when every byte was written, else nil, the message of the error
 * number and the number; the error when the file is closed (io.write,
 * leaf_00de7d70.cpp, and the handle's "write", leaf_00de9e30.cpp) */
int FUN_00de97e0(lua_State *state, HksIoFile *file, int first, int last) /* derived name */
{
    if (!file)
        return FUN_00dbe320(state, "can't write to a closed file");
    clearerr(file->file);
    size_t written = 0;
    size_t total = 0;
    for (int argument = first; argument <= last; ++argument) {
        size_t length = 0;
        const char *string = FUN_00dd3730(state, argument, &length);
        total += length;
        written += fwrite(string, 1, length, file->file);
    }
    if (total == written) {
        pushBoolean(state, true);
        return 1;
    }
    pushNil(state);
    const int error = errno;
    pushString(state, strerror(error));
    pushInteger(state, error);
    return 3;
}
