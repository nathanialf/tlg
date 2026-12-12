/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* the music's script functions (derived names; func_008ed750.cpp and its
 * neighbours) */
int FUN_008e52d0(lua_State *state); /* derived name */
int FUN_008e5370(lua_State *state); /* derived name */
int FUN_008e5400(lua_State *state); /* derived name */
int FUN_008e54a0(lua_State *state); /* derived name */
int FUN_008e5530(lua_State *state); /* derived name */
int FUN_008e55d0(lua_State *state); /* derived name */
int FUN_008e5660(lua_State *state); /* derived name */
int FUN_008e5710(lua_State *state); /* derived name */
int FUN_008e57b0(lua_State *state); /* derived name */
int FUN_008e5930(lua_State *state); /* derived name */
int FUN_008e5ab0(lua_State *state); /* derived name */
int FUN_008e5b70(lua_State *state); /* derived name */
int FUN_008e5c30(lua_State *state); /* derived name */
int FUN_008e5cf0(lua_State *state); /* derived name */
int FUN_008e5db0(lua_State *state); /* derived name */
int FUN_008e5e60(lua_State *state); /* derived name */
int FUN_008e5f00(lua_State *state); /* derived name */
int FUN_008e5fa0(lua_State *state); /* derived name */
int FUN_008e6030(lua_State *state); /* derived name */
int FUN_008e60c0(lua_State *state); /* derived name */
int FUN_008e6190(lua_State *state); /* derived name */
int FUN_008e6260(lua_State *state); /* derived name */
int FUN_008e6300(lua_State *state); /* derived name */
int FUN_008e63a0(lua_State *state); /* derived name */
int FUN_008e6480(lua_State *state); /* derived name */
int FUN_008e6520(lua_State *state); /* derived name */
int FUN_008e6800(lua_State *state); /* derived name */
int FUN_008e68d0(lua_State *state); /* derived name */
int FUN_008e6be0(lua_State *state); /* derived name */
int FUN_008e6d10(lua_State *state); /* derived name */
int FUN_008e7980(lua_State *state); /* derived name */
int FUN_008e7ca0(lua_State *state); /* derived name */
int FUN_008e7ec0(lua_State *state); /* derived name */
int FUN_008e8010(lua_State *state); /* derived name */
int FUN_008e8080(lua_State *state); /* derived name */
int FUN_008e8130(lua_State *state); /* derived name */
int FUN_008e81d0(lua_State *state); /* derived name */
int FUN_008e8310(lua_State *state); /* derived name */
int FUN_008e85f0(lua_State *state); /* derived name */
int FUN_008eb2f0(lua_State *state); /* derived name */
int FUN_008eb530(lua_State *state); /* derived name */

/* The forty-one script names ("MSC_...") and their descriptions, the base's
 * own string objects (name, then description). */
extern const char D_159cb1c[14];
extern const char D_159cb2a[20];
extern const char D_159cb3e[14];
extern const char D_159cb4c[16];
extern const char D_159cb5c[15];
extern const char D_159cb6b[21];
extern const char D_159cb80[15];
extern const char D_159cb8f[17];
extern const char D_159cba0[16];
extern const char D_159cbb0[22];
extern const char D_159cbc6[16];
extern const char D_159cbd6[18];
extern const char D_159cbe8[18];
extern const char D_159cbfa[24];
extern const char D_159cc12[18];
extern const char D_159cc24[20];
extern const char D_159cc38[20];
extern const char D_159cc4c[27];
extern const char D_159cc67[20];
extern const char D_159cc7b[27];
extern const char D_159cc96[20];
extern const char D_159ccaa[22];
extern const char D_159ccc0[20];
extern const char D_159ccd4[22];
extern const char D_159ccea[21];
extern const char D_159ccff[23];
extern const char D_159cd16[21];
extern const char D_159cd2b[23];
extern const char D_159cd42[17];
extern const char D_159cd53[23];
extern const char D_159cd6a[17];
extern const char D_159cd7b[19];
extern const char D_159cd8e[14];
extern const char D_159cd9c[20];
extern const char D_159cdb0[15];
extern const char D_159cdbf[17];
extern const char D_159cdd0[17];
extern const char D_159cde1[19];
extern const char D_159cdf4[21];
extern const char D_159ce09[35];
extern const char D_159ce2c[20];
extern const char D_159ce40[34];
extern const char D_159ce62[19];
extern const char D_159ce75[25];
extern const char D_159ce8e[19];
extern const char D_159cea1[21];
extern const char D_159ceb6[20];
extern const char D_159ceca[26];
extern const char D_159cee4[20];
extern const char D_159cef8[22];
extern const char D_159cf0e[18];
extern const char D_159cf20[20];
extern const char D_159cf34[19];
extern const char D_159cf47[21];
extern const char D_159cf5c[19];
extern const char D_159cf6f[24];
extern const char D_159cf87[13];
extern const char D_159cf94[18];
extern const char D_159cfa6[18];
extern const char D_159cfb8[23];
extern const char D_159cfcf[20];
extern const char D_159cfe3[25];
extern const char D_159cffc[21];
extern const char D_159d011[26];
extern const char D_159d02b[23];
extern const char D_159d042[28];
extern const char D_159d05e[14];
extern const char D_159d06c[16];
extern const char D_159d07c[27];
extern const char D_159d097[32];
extern const char D_159d0b7[27];
extern const char D_159d0d2[29];
extern const char D_159d0ef[27];
extern const char D_159d10a[34];
extern const char D_159d12c[15];
extern const char D_159d13b[27];
extern const char D_159d156[9];
extern const char D_159d15f[13];
extern const char D_159d16c[21];
extern const char D_159d181[23];
extern const char D_159d198[13];
extern const char D_159d1a5[34];

/* derived name: registers the music's script functions with their
 * descriptions (called by Object016b02e0's constructor: 0x8d1feb); the
 * registry is read again for each and not tested for null; returns 1 */
// NONMATCHING: 247/251 at 1528 bytes of 1528 in the mini with func_008ed750.cpp (round 1770C, 2
// compiles); 169/251 single-unit. docs/COOKBOOK.md 20542: a handler defined in the module is a
// `lea` placed after the name's (the base's order), one only declared is formed first. Thirty-nine
// handlers are defined in func_008ed750.cpp and their sites are the base's; the two left are the
// sites of FUN_008e6d10 (3180 bytes) and FUN_008e85f0 (11517 bytes), not written: the row waits
// for their units.
int FUN_008e4cd0()
{
    FUN_00c87e30(D_5938c40->functions, D_159cb1c, FUN_008e52d0, D_159cb2a);
    FUN_00c87e30(D_5938c40->functions, D_159cb3e, FUN_008e5370, D_159cb4c);
    FUN_00c87e30(D_5938c40->functions, D_159cb5c, FUN_008e5400, D_159cb6b);
    FUN_00c87e30(D_5938c40->functions, D_159cb80, FUN_008e54a0, D_159cb8f);
    FUN_00c87e30(D_5938c40->functions, D_159cba0, FUN_008e5530, D_159cbb0);
    FUN_00c87e30(D_5938c40->functions, D_159cbc6, FUN_008e55d0, D_159cbd6);
    FUN_00c87e30(D_5938c40->functions, D_159cbe8, FUN_008e5660, D_159cbfa);
    FUN_00c87e30(D_5938c40->functions, D_159cc12, FUN_008e5710, D_159cc24);
    FUN_00c87e30(D_5938c40->functions, D_159cc38, FUN_008e57b0, D_159cc4c);
    FUN_00c87e30(D_5938c40->functions, D_159cc67, FUN_008e5930, D_159cc7b);
    FUN_00c87e30(D_5938c40->functions, D_159cc96, FUN_008e5ab0, D_159ccaa);
    FUN_00c87e30(D_5938c40->functions, D_159ccc0, FUN_008e5b70, D_159ccd4);
    FUN_00c87e30(D_5938c40->functions, D_159ccea, FUN_008e5c30, D_159ccff);
    FUN_00c87e30(D_5938c40->functions, D_159cd16, FUN_008e5cf0, D_159cd2b);
    FUN_00c87e30(D_5938c40->functions, D_159cd42, FUN_008e5db0, D_159cd53);
    FUN_00c87e30(D_5938c40->functions, D_159cd6a, FUN_008e5e60, D_159cd7b);
    FUN_00c87e30(D_5938c40->functions, D_159cd8e, FUN_008e5f00, D_159cd9c);
    FUN_00c87e30(D_5938c40->functions, D_159cdb0, FUN_008e5fa0, D_159cdbf);
    FUN_00c87e30(D_5938c40->functions, D_159cdd0, FUN_008e6030, D_159cde1);
    FUN_00c87e30(D_5938c40->functions, D_159cdf4, FUN_008e60c0, D_159ce09);
    FUN_00c87e30(D_5938c40->functions, D_159ce2c, FUN_008e6190, D_159ce40);
    FUN_00c87e30(D_5938c40->functions, D_159ce62, FUN_008e6260, D_159ce75);
    FUN_00c87e30(D_5938c40->functions, D_159ce8e, FUN_008e6300, D_159cea1);
    FUN_00c87e30(D_5938c40->functions, D_159ceb6, FUN_008e63a0, D_159ceca);
    FUN_00c87e30(D_5938c40->functions, D_159cee4, FUN_008e6480, D_159cef8);
    FUN_00c87e30(D_5938c40->functions, D_159cf0e, FUN_008e6520, D_159cf20);
    FUN_00c87e30(D_5938c40->functions, D_159cf34, FUN_008e6800, D_159cf47);
    FUN_00c87e30(D_5938c40->functions, D_159cf5c, FUN_008e68d0, D_159cf6f);
    FUN_00c87e30(D_5938c40->functions, D_159cf87, FUN_008e6be0, D_159cf94);
    FUN_00c87e30(D_5938c40->functions, D_159cfa6, FUN_008e6d10, D_159cfb8);
    FUN_00c87e30(D_5938c40->functions, D_159cfcf, FUN_008e7980, D_159cfe3);
    FUN_00c87e30(D_5938c40->functions, D_159cffc, FUN_008e7ca0, D_159d011);
    FUN_00c87e30(D_5938c40->functions, D_159d02b, FUN_008e7ec0, D_159d042);
    FUN_00c87e30(D_5938c40->functions, D_159d05e, FUN_008e8010, D_159d06c);
    FUN_00c87e30(D_5938c40->functions, D_159d07c, FUN_008e8080, D_159d097);
    FUN_00c87e30(D_5938c40->functions, D_159d0b7, FUN_008e8130, D_159d0d2);
    FUN_00c87e30(D_5938c40->functions, D_159d0ef, FUN_008e81d0, D_159d10a);
    FUN_00c87e30(D_5938c40->functions, D_159d12c, FUN_008e8310, D_159d13b);
    FUN_00c87e30(D_5938c40->functions, D_159d156, FUN_008e85f0, D_159d15f);
    FUN_00c87e30(D_5938c40->functions, D_159d16c, FUN_008eb2f0, D_159d181);
    FUN_00c87e30(D_5938c40->functions, D_159d198, FUN_008eb530, D_159d1a5);
    return 1;
}
