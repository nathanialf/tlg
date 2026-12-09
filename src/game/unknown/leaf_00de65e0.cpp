/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: Lua's getfield of the os library (leaf_00de6a00.cpp): the
 * table's (argument 1) field `key` as an integer */
int FUN_00de6a00(lua_State *s, const char *key, int optional);

/* derived name: Lua's os_time, the os library's "time" (its entry in the
 * table at 0x16bcd50): the current time with no argument, else the time of
 * the date in the table at argument 1 (the year, the month and the day
 * required, the hour, the minute and the second optional); the error when
 * the C library cannot make it */
// NONMATCHING: 128/143, 511 bytes for 510: hksi_hksL_checktable's test only (the checktable class): the base
// tests 5 and 12 each beside the 9-or-10 test (`lea eax, [rcx-9]; cmp 1; seta`, `test dl, al`); here 5 or 12
// first. The frame (the 40-byte struct tm) and isdst's store before the pop are the base's (round 1691E)
// Round 1693E (finding 1690E-2 / 1691E): the two shapes are two inlining histories of ONE check. With
// hksi_hksL_checktable reading the type through hksi_lua_type twice (the general reader, any index) this
// function is equal single-unit (143 instructions, 510 bytes), but the row FUN_00dee3a0 and the drafts FUN_00ddf100 and FUN_00ddedd0
// (the base's three factored sites, `or dl, dil`) then lose their test; a `static inline` forwarder at
// those three sites kept both shapes and was REFUSED (it emits nothing, works only by its linkage through
// the inliner's deferral, Inliner.cpp:351-399). Open: what gives rawset, table.insert and table.maxn the
// check's body run through the unit's passes with the index unknown, under the general reader.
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
        /* the table's "isdst" as a truth, -1 when it is nil (Lua's
         * getboolfield), stored before the field is popped (0xde6757) */
        hksi_lua_getfield(s, 1, "isdst");
        ts.tm_isdst = typeAt(s, -1) == 0 ? -1 : booleanAtUnchecked(s, -1);
        hksi_lua_pop(s, 1);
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
