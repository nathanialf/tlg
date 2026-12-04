/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00e5b7e0.h"
#include "tlg_hks.h"

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    Object00e5b7e0 *files; /* +0x28, derived name */
};

extern Object05938c40 *D_5938c40;

/* derived names: the script C function "GetWritable" (its description
 * "GetWritable(path)"), registered by FUN_001db8b0 (lea at 0x1ddeeb)
 * through FUN_00c87e30: whether the path may be written, by the status
 * slot 12 of the file system reads for it: true when that has no status
 * for the path or the owner may write it, false without a file system;
 * one result */
int FUN_008d5d80(lua_State *state)
{
    HksObject *value = state->base;
    const char *path = value < state->top ? FUN_00db6b20(state, value, 0) : 0;
    if (Object00e5b7e0 *files = D_5938c40->files) {
        Record00e5b7e0 record;
        if (!files->slot12(path, &record) || record.access & 2) {
            pushBoolean(state, true);
            return 1;
        }
    }
    pushBoolean(state, false);
    return 1;
}
