/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: an optional integer argument, the default when it is
 * absent (FUN_00dc0440), lua_newuserdata (FUN_00dba890) and the match of a
 * compiled pattern in a string from an index: whether it matched, the
 * match's first and last positions and its captures written (FUN_00dc2730);
 * their bodies not written */
int FUN_00dc0440(lua_State *s, int argument, int def);
void *FUN_00dba890(lua_State *state, unsigned long size);

/* derived name: a capture of a match: its start in the string and its end,
 * -1 for a position capture (FUN_00dc2730 writes them) */
struct HksCapture {
    int start;
    int end;
};

int FUN_00dc2730(HksPattern *pattern, const char *s, long init, size_t length, long *start,
                 long *end, HksCapture *captures);

/* derived name: Lua's lua_isboolean: whether an argument is a boolean (tag
 * 1; false past the frame's top) */
static inline bool isBoolean(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    return value < state->top && (value->type & 0xf) == 1;
}

/* derived name: Lua's str_find_aux, the string library's find (find true,
 * FUN_00de17f0) and match (FUN_00de1800): the pattern of the second
 * argument compiled (plain with find's fourth argument) and matched in the
 * first from the third position; find returns the match's first and last
 * positions, then the captures; nil without a match */
int FUN_00de2b10(lua_State *state, int find) /* derived name */
{
    size_t ls = 0;
    size_t lp = 0;
    const char *s = hksi_luaL_checklstring(state, 1, &ls);
    const char *p = hksi_luaL_checklstring(state, 2, &lp);
    int init = FUN_00dc0440(state, 3, 1);
    if (init < 0)
        init += (int)ls + 1;
    else if (init == 0)
        init = 1;
    int plain = 0;
    if (find)
        plain = isBoolean(state, 4) ? toBoolean(state, 4) : FUN_00dc0440(state, 4, 0);
    u8 memory[0x830];
    HksPattern *pattern = FUN_00dc1c70(state, p, lp, plain, memory);
    if (!pattern)
        return FUN_00dbe320(state, "pattern parsing error");
    HksCapture *captures = 0;
    if (pattern->captureCount)
        captures = static_cast<HksCapture *>(
            FUN_00dba890(state, pattern->captureCount * sizeof(HksCapture)));
    long start = init;
    long end = 0;
    if (!FUN_00dc2730(pattern, s, init - 1, ls, &start, &end, captures)) {
        pushNil(state);
        return 1;
    }
    if (find) {
        pushInteger(state, start + 1);
        pushInteger(state, end);
    }
    if (captures) {
        for (int i = 0; i < pattern->captureCount; ++i) {
            if (captures[i].end == -1)
                pushInteger(state, captures[i].start + 1);
            else
                FUN_013aacc0(state, s + captures[i].start, captures[i].end - captures[i].start);
        }
        return pattern->captureCount + (find ? 2 : 0);
    }
    if (find)
        return 2;
    FUN_013aacc0(state, s + start, end - start);
    return 1;
}
