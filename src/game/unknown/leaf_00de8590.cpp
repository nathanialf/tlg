/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* luaL_getmetatable (leaf_00dd4020.cpp) */
void FUN_00dd4020(lua_State *s, const char *name);

/* derived name: Lua's lua_rawequal by its operands (leaf_00db79f0.cpp) */
int FUN_00db79f0(lua_State *state, const HksObject *a, const HksObject *b);

/* derived name: Lua's lua_rawequal by its arguments, inlined: whether the
 * values at two indices are raw equal (FUN_00db79f0), false when either is
 * outside the frame (leaf_00dee190.cpp's) */
static inline int rawEqual(lua_State *s, int index1, int index2)
{
    HksObject *o1;
    HksObject *o2;
    const int outside1 = indexToHksObjectSafe(s, index1, &o1);
    const int outside2 = indexToHksObjectSafe(s, index2, &o2);
    return outside1 || outside2 ? 0 : FUN_00db79f0(s, o1, o2);
}

/* derived name: a file of the io library, the userdata's value: the
 * stream, null once closed */
struct HksFile { /* derived name */
    void *stream;
};

/* The io library's "type" (its table at 0x16bca90, name and function in
 * turn): "file" for a file of the library (a userdata whose metatable is
 * the registry's "FILE*"), "closed file" for one closed, nil for any other
 * value; one result. */
// NONMATCHING: 16 bytes short (439 against 455): the base reads the argument through a select (`xor eax, eax; cmp; cmovb rax, rcx`, toUserdata's null past the top) and keeps top/base in rdx/rcx, the build branches on the bound.
int FUN_00de8590(lua_State *s) /* derived name */
{
    luaL_checkany(s, 1);
    HksFile *file = static_cast<HksFile *>(toUserdata(s, 1));
    FUN_00dd4020(s, "FILE*");
    if (!file || !getMetatable(s, 1) || !rawEqual(s, -2, -1)) {
        setTop(s, 0);
        pushNil(s);
    } else {
        setTop(s, 0);
        if (file->stream)
            FUN_013aacc0(s, "file", 4);
        else
            FUN_013aacc0(s, "closed file", 11);
    }
    return 1;
}
