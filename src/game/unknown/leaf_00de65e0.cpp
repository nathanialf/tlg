/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: Lua's getfield of the os library (leaf_00de6a00.cpp): the
 * table's (argument 1) field `key` as an integer */
int FUN_00de6a00(lua_State *s, const char *key, int optional);

/* derived name: Lua's getboolfield of the os library: the table's (argument
 * 1) field `key` as a truth, -1 when it is nil */
static inline int getBoolField(lua_State *s, const char *key)
{
    hksi_lua_getfield(s, 1, key);
    const int result = typeAt(s, -1) == 0 ? -1 : booleanAtUnchecked(s, -1);
    hksi_lua_pop(s, 1);
    return result;
}

/* derived name: Lua's os_time, the os library's "time" (its entry in the
 * table at 0x16bcd50): the current time with no argument, else the time of
 * the date in the table at argument 1 (the year, the month and the day
 * required, the hour, the minute and the second optional); the error when
 * the C library cannot make it */
// NONMATCHING: hksi_hksL_checktable's test only (the checktable class): the base tests 5 and 12 each
// beside the 9-or-10 test (`lea eax, [rcx-9]; cmp 1; seta`, `test dl, al`); here 5 or 12 first
int FUN_00de65e0(lua_State *s) /* derived name */
{
    time_t t;
    if (argumentCount(s) == 0) {
        t = time(0);
    } else {
        hksi_hksL_checktable(s, 1);
        struct tm ts;
        ts.tm_year = FUN_00de6a00(s, "year", 0) - 1900;
        ts.tm_mon = FUN_00de6a00(s, "month", 0) - 1;
        ts.tm_mday = FUN_00de6a00(s, "day", 0);
        ts.tm_hour = FUN_00de6a00(s, "hour", 1);
        ts.tm_min = FUN_00de6a00(s, "min", 1);
        ts.tm_sec = FUN_00de6a00(s, "sec", 1);
        ts.tm_isdst = getBoolField(s, "isdst");
        t = mktime(&ts);
        if (t == (time_t)-1) {
            FUN_00dbe320(s,
                         "error in getting time for year(%d), month(%d), day(%d), hours(%d), "
                         "minute(%d), and second(%d)",
                         ts.tm_year, ts.tm_mon, ts.tm_mday, ts.tm_hour, ts.tm_min, ts.tm_sec);
            return 1;
        }
    }
    pushInteger(s, (int)t);
    return 1;
}
