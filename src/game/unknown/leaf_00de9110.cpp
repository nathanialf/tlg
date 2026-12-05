/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: the script's file handle and its box (as leaf_00de9a00.cpp
 * names them): the stream and the allocation function, with its user data,
 * that made the 0x18-byte handle; the box's kind (2 a standard stream) */
struct FileHandle00de9a50 /* derived name */
{
    FILE *file;                                                              /* +0x0 */
    void *(*allocate)(void *user, void *block, size_t size, size_t newSize); /* +0x8 */
    void *user;                                                              /* +0x10 */
};

struct FileBox00de9a00 /* derived name */
{
    FileHandle00de9a50 *handle; /* +0x0 */
    int kind;                   /* +0x8 */
};

FileBox00de9a00 *FUN_00dd3dd0(lua_State *state, const char *type); /* derived name */

/* derived name: the "close" entry of the "FILE*" handle's binding table at
 * 0x16bca10 (Lua's aux_close by its use: io_close and the handle's "__gc"
 * call it): the file of the box FUN_00dd3dd0 finds for the state closed and
 * its handle freed, unless it is a standard stream (kinds 0 and 3 are
 * closed, any other kind only let go) */
// NONMATCHING: the switch's order only (every block and store equal): the base tests 0, 2, 3;
// here 0, 3, 2, because the "Cannot close" block follows the switch in the IR and the case
// lowering swaps it last to fall through (SelectionDAGBuilder.cpp:7938, all weights equal); in the
// base the default's block follows the switch (as when pushresult is a helper threaded late by
// JumpThreading, which then merges the two arms' top stores) (41/89, 347 bytes against 331)
int FUN_00de9110(lua_State *state) /* derived name */
{
    FileBox00de9a00 *box = FUN_00dd3dd0(state, "FILE*");
    FileHandle00de9a50 *handle = box->handle;
    if (!handle)
        return FUN_00dbe320(state, "try to close a closed file");
    int ok = 1;
    switch (box->kind) {
    case 2:
        pushNil(state);
        FUN_013aacc0(state, "Cannot close std file.", sizeof("Cannot close std file.") - 1);
        return 2;
    case 0:
    case 3:
        ok = fclose(handle->file) != -1;
        handle->allocate(handle->user, handle, sizeof(FileHandle00de9a50), 0);
        box->handle = 0;
        break;
    default:
        box->handle = 0;
        break;
    }
    if (ok) {
        pushBoolean(state, true);
        return 1;
    }
    pushNil(state);
    const int error = errno;
    pushString(state, strerror(error));
    pushInteger(state, error);
    return 3;
}
