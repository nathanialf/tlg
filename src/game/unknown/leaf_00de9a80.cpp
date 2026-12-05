/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

typedef int (*lua_CFunction)(lua_State *state);

/* derived names: the VM's push of a named C function with upvalues popped
 * into it (the other parameters not traced; leaf_00ded030.cpp) and the
 * io library's line iterator (FUN_00de8e30) */
void FUN_00dd6ba0(lua_State *state, lua_CFunction function, int upvalues, const char *name,
                  int unknown4, int unknown5);
int FUN_00de8e30(lua_State *state);

/* derived name: Lua's aux_lines by its use (a file's lines): the frame cut
 * to the file, a count of 0 pushed, and the iterator "io_lines_iterator"
 * returned holding both as its upvalues */
// NONMATCHING: the iterator's address (`lea rsi`) is formed before the count's push stores (the base
// forms it after them, before `mov edx, 2`); single-file and whole module alike
int FUN_00de9a80(lua_State *s)
{
    hksi_lua_pushvalue(s, 1);
    setTop(s, 1);
    pushInteger(s, 0);
    FUN_00dd6ba0(s, FUN_00de8e30, 2, "io_lines_iterator", 1, 0);
    return 1;
}
