/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3730.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ac7420 (1891 bytes) is this unit's static
 * initializer: after the header's vectors and the file's names it fills the
 * twelve entries of the table at 0x582ba10 (the keys 0x79, 0x64, 0x65, 0x52,
 * 0x50, 0x5d, 0x5e and others, each with two names and an int) and
 * registers the table's destructor (FUN_00ac7b90, `lea rdi` at 0xac7b27)
 * with __cxa_atexit. FUN_00ac6280 (leaf_00ac6280.cpp) looks a key up in it. */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_582bc60(D_15cb5dd, false);
Name D_582bc64(D_15cb5e6, false);
static Name D_582bc68; /* derived name: the empty name the last entry copies */

extern const char D_15a7f48[15];
extern const char D_15a7f57[9];
extern const char D_15a7d16[21];
extern const char D_15a7d2b[15];
extern const char D_15a7d3a[34];
extern const char D_15a7d5c[28];
extern const char D_15a7d78[33];
extern const char D_15a7d99[27];
extern const char D_15a7db4[23];
extern const char D_15a7dcb[16];
extern const char D_15a7ddb[14];
extern const char D_15a8b56[27];
extern const char D_15a7de9[13];
extern const char D_15a8b1a[26];
extern const char D_15a7df6[17];
extern const char D_15a7e07[22];
extern const char D_15a7e1d[22];
extern const char D_15a7e33[27];
extern const char D_15a7cb7[16];
extern const char D_15a7cc7[24];
extern const char D_15a7cdf[28];
extern const char D_15a7cfb[27];

Name D_582bb2c(D_15a7cb7, false);
Name D_582bb20(D_15a7cc7, false);
Name D_582bb24(D_15a7cdf, false);
Name D_582bb28(D_15a7cfb, false);

Vector4 D_582bb00(1.0f, 1.0f, 1.0f, 1.0f);  /* derived name: not traced */
Vector4 D_582bb10(3.0f, 3.0f, 12.0f, 1.0f); /* derived name: not traced */

static Entry0582ba10 D_582ba10[] = {
    {121, 0, Name(D_15a7f48, false), Name(D_15a7f57, false), -1},
    {0, 0, Name(D_15a7d16, false), Name(D_15a7d2b, false), 25},
    {1, 1, Name(D_15a7d3a, false), Name(D_15a7d5c, false), 25},
    {2, 1, Name(D_15a7d78, false), Name(D_15a7d99, false), 25},
    {112, 1, Name(D_15a7db4, false), Name(D_15a7dcb, false), -1},
    {100, 0, Name(D_15a7ddb, false), Name(D_15a8b56, false), -1},
    {101, 0, Name(D_15a7de9, false), Name(D_15a8b1a, false), -1},
    {82, 0, Name(D_15a7df6, false), Name(D_15a7df6, false), -1},
    {80, 0, Name(D_15a7e07, false), Name(D_15a7e07, false), -1},
    {93, 0, Name(D_15a7e1d, false), Name(D_15a7e1d, false), -1},
    {94, 0, Name(D_15a7e1d, false), Name(D_15a7e33, false), 92},
    {-1, 0, Name(D_582bc68), Name(D_582bc68), 0},
};
