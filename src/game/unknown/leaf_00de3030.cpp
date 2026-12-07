/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_dump.h"
#include "tlg_hks_gc.h"
#include "tlg_hks_memory.h"

/* derived names: the dump of a table into a buffer (FUN_00de3860,
 * leaf_00de3860.cpp) and Lua's lua_pcall (their bodies here not written) */
int FUN_00de3860(lua_State *state);
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* FUN_00de3030: a script C function of the serialize library (its table at
 * 0x16bced0, leaf_00dc1c40.cpp): its first two arguments, the second
 * required, dumped by "persist_wrapper" (FUN_00de3860) called protected
 * with a buffer of 1024 bytes to start (a light userdata, the third
 * argument), the wrapper's result left; the buffer given back, then the
 * error raised again when the call failed. derived name */
// NONMATCHING: 628 bytes for 628 (round 1380E, 1 compile): 150/154 single-unit (FUN_00de3860's address a GOT
// load), 152/154 in a mini with leaf_00de3860.cpp and leaf_013c8890.cpp: hksi_lua_insert's preheader has
// `lea rsi, [rax-0x10]` (the moving slot) before `dec edx` (the count); the base has the count first. The
// matched users of hksi_lua_insert (FUN_00de7e90, FUN_00dee5d0) hold the slot in a register already and have
// no `lea` there. Next: the header phis' order after LoopStrengthReduce on this unit (PHI elimination
// places the preheader's copies in that order, cookbook 2054's mechanism), against the inline's i and q.
int FUN_00de3030(lua_State *state)
{
    luaL_checkany(state, 2);
    setTop(state, 2);
    DumpBuffer013c8890 buffer;
    buffer.state = reinterpret_cast<HksState00dd1740 *>(state);
    buffer.data = static_cast<char *>(FUN_013bd790(state, 1024, 21));
    buffer.capacity = 1024;
    buffer.size = 0;
    hksi_hks_pushnamedcclosure(state, FUN_00de3860, "persist_wrapper");
    hksi_lua_insert(state, 1);
    pushLightUserdata(state, &buffer);
    const int status = FUN_00d95600(state, 3, 1, 0);
    externalFree(buffer.state, buffer.data, buffer.capacity, 21);
    if (status)
        FUN_00db3c80(state, -100);
    return 1;
}
