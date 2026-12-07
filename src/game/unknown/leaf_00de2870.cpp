/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: Lua's gmatch_aux, the iterator gmatch (FUN_00de2460)
 * returns ("gmatch_iterator"): its upvalues are the compiled pattern, the
 * position to match from, the string and, when the pattern has captures, a
 * userdata with room for them; the next match's captures (or the whole
 * match) pushed and the position moved past it (one past an empty match),
 * nil when there is none */
// NONMATCHING: 118/175 single-unit and in a module with FUN_00dc2730's body (149 aligned);
// every block the base's. Left: the base reads the match's start and end once (after the
// capture loop, before the whole-match push) and keeps them in registers to the join. In
// the module the matcher's start and end are nocapture (FunctionAttrs, measured in the
// link stage's IR), so the push no longer clobbers them, but the join's loads are not
// PRE'd: they are unavailable on the capture branch's three exits (count not positive,
// after the stack grows, the loop's end) and GVN's load PRE takes one. The base's
// capture branch reaches the join through one block (0xde29fb): what makes it one is
// the next lead.
int FUN_00de2870(lua_State *s) /* derived name */
{
    size_t length = 0;
    HksPattern *pattern =
        static_cast<HksPattern *>(userdataOf(indexToHksObjectFast(s, lua_upvalueindex(1))));
    long start = (int)FUN_00db6f40(s, indexToHksObjectFast(s, lua_upvalueindex(2)));
    const char *string = FUN_00db6b20(s, indexToHksObjectFast(s, lua_upvalueindex(3)), &length);
    HksCapture *captures = 0;
    if (pattern->captureCount)
        captures =
            static_cast<HksCapture *>(userdataOf(indexToHksObjectFast(s, lua_upvalueindex(4))));
    long end = 0;
    if (!FUN_00dc2730(pattern, string, start, length, &start, &end, captures)) {
        pushNil(s);
        return 1;
    }
    int n;
    if (captures) {
        hksi_luaL_checkstack(s, pattern->captureCount, "too many captures");
        for (int i = 0; i < pattern->captureCount; ++i) {
            if (captures[i].end == -1)
                pushInteger(s, captures[i].start + 1);
            else
                FUN_013aacc0(s, string + captures[i].start, captures[i].end - captures[i].start);
        }
        n = pattern->captureCount;
    } else {
        FUN_013aacc0(s, string + start, end - start);
        n = 1;
    }
    if (start == end)
        ++end;
    pushInteger(s, end);
    hksi_lua_replace(s, lua_upvalueindex(2));
    return n;
}
