/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_hash00c6a3b0.h"

/* derived names: the hash of a path's file name (FUN_00532bf0 and
 * FUN_005330f0 call it): what follows the path's last '/', cut before "_#",
 * copied to a buffer of 1024 bytes, and lookup3's hash of it (FUN_00c6a3b0
 * from the state 0xdeadbeef three times, then the final mix), as
 * FUN_00534330 does for an object's name. The same body is at 0xd84ba0. */
u32 FUN_009062e0(const char *path) /* derived name */
{
    const char *name;
    const char *next = path;
    const char *slash;
    do {
        name = next;
        slash = strchr(name, '/');
        next = slash + 1;
    } while (slash);
    if (name == 0)
        name = path;
    char buffer[1024];
    strcpy(buffer, name);
    char *mark = strstr(buffer, "_#");
    if (mark)
        *mark = 0;
    HashState00c6a3b0 state;
    state.a = state.b = state.c = 0xdeadbeef;
    FUN_00c6a3b0(&state, reinterpret_cast<const u32 *>(buffer), strlen(buffer));
    return finalHash(state);
}
