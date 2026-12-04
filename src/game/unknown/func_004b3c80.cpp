/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: FUN_004b3c80 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies, then
 * its names, among them the empty name D_57d7e9c, and two lists that end with
 * a copy of it, each destroyed by the array destructor the compiler writes for
 * it (0x4b4c60, 0x4b4cd0). What reads the lists is not traced. */

// NONMATCHING: only the empty name and the lists are written (the initializer FUN_004b3c80, 0xde0
// bytes, also builds the vector constants and the file's other names, not written here).

/* a name with a value (1, 2 or 3; 0 at the end) */
struct Pair004b3c80 { /* derived name */
    Name name;        /* +0x0 */
    int value;        /* +0x4 */
};

/* an index, a name and a float (-1, 0, 0.33, 0.66 or 1) */
struct Triple004b3c80 { /* derived name */
    int index;          /* +0x0: 0 to 19 in order */
    Name name;          /* +0x4 */
    float unknown8;     /* +0x8 */
};

static Name D_57d7e9c; /* derived name */

extern const char D_156ee15[24];
extern const char D_156ee2d[22];
extern const char D_156ee43[25];
extern const char D_156ee5c[23];
extern const char D_156ee73[26];
extern const char D_156ee8d[30];
extern const char D_156eeab[28];
extern const char D_156eec7[28];
extern const char D_156eee3[29];
extern const char D_156ef00[27];
extern const char D_156ef1b[27];
extern const char D_156ef36[38];
extern const char D_156ef5c[36];
extern const char D_156ef80[30];
extern const char D_156ef9e[28];
extern const char D_156efba[37];
extern const char D_156efdf[35];
extern const char D_156f002[29];
extern const char D_156f01f[27];
extern const char D_156f03a[44];
extern const char D_156f066[46];
extern const char D_156f094[45];
extern const char D_156f0c1[47];
extern const char D_156f0f0[47];
extern const char D_156f11f[49];
extern const char D_156f150[34];
extern const char D_156f172[36];
extern const char D_156f196[35];
extern const char D_156f1b9[37];
extern const char D_156f1de[18];
extern const char D_156f1f0[34];
extern const char D_156f212[35];
extern const char D_156f235[20];
extern const char D_156f249[24];
extern const char D_15ca28d[10];
extern const char D_15cafd4[11];
extern const char D_15cafec[12];
extern const char D_15caff8[15];
extern const char D_15cb026[11];
extern const char D_15cb03e[12];
extern const char D_15cb04a[15];
extern const char D_15cb078[11];
extern const char D_15cb090[12];
extern const char D_15cb0c5[11];
extern const char D_15cb0dd[12];
extern const char D_15cb0f3[13];
extern const char D_15cb137[11];
extern const char D_15cb18f[11];
extern const char D_15cb1d1[11];
extern const char D_15cb216[9];
extern const char D_15cb21f[8];
extern const char D_15cb239[9];
extern const char D_15cb254[8];

/* destroyed by FUN_004b4c60 */
static Pair004b3c80 D_57d7b40[] = {
    {Name(D_156ee15, false), 1}, {Name(D_156ee2d, false), 1}, {Name(D_156ee43, false), 1},
    {Name(D_156ee5c, false), 1}, {Name(D_156ee73, false), 1}, {Name(D_156ee8d, false), 1},
    {Name(D_156eeab, false), 1}, {Name(D_156eec7, false), 1}, {Name(D_156eee3, false), 1},
    {Name(D_156ef00, false), 1}, {Name(D_156ef1b, false), 1}, {Name(D_156ef36, false), 2},
    {Name(D_156ef5c, false), 2}, {Name(D_156ef80, false), 2}, {Name(D_156ef9e, false), 2},
    {Name(D_156efba, false), 2}, {Name(D_156efdf, false), 2}, {Name(D_156f002, false), 2},
    {Name(D_156f01f, false), 2}, {Name(D_156f03a, false), 1}, {Name(D_156f066, false), 1},
    {Name(D_156f094, false), 1}, {Name(D_156f0c1, false), 1}, {Name(D_156f0f0, false), 1},
    {Name(D_156f11f, false), 1}, {Name(D_156f150, false), 1}, {Name(D_156f172, false), 1},
    {Name(D_156f196, false), 1}, {Name(D_156f1b9, false), 1}, {Name(D_156f1de, false), 1},
    {Name(D_156f1f0, false), 1}, {Name(D_156f212, false), 1}, {Name(D_156f235, false), 1},
    {Name(D_156f249, false), 3}, {Name(D_57d7e9c), 0}};

/* destroyed by FUN_004b4cd0 */
static Triple004b3c80 D_57d7c60[] = {
    {0, Name(D_15cb254, false), -1.0f},  {1, Name(D_15ca28d, false), -1.0f},
    {2, Name(D_15cb0f3, false), 0.0f},   {3, Name(D_15cafd4, false), -1.0f},
    {4, Name(D_15cb026, false), -1.0f},  {5, Name(D_15cb078, false), -1.0f},
    {6, Name(D_15cb0c5, false), -1.0f},  {7, Name(D_15caff8, false), -1.0f},
    {8, Name(D_15cb04a, false), -1.0f},  {9, Name(D_15cb090, false), -1.0f},
    {10, Name(D_15cb0dd, false), -1.0f}, {11, Name(D_15cb21f, false), -1.0f},
    {12, Name(D_15cb216, false), -1.0f}, {13, Name(D_15cb239, false), -1.0f},
    {14, Name(D_15cb137, false), 0.33f}, {15, Name(D_15cb18f, false), 0.66f},
    {16, Name(D_15cb1d1, false), 1.0f},  {17, Name(D_15cafec, false), -1.0f},
    {18, Name(D_15cb03e, false), -1.0f}, {19, Name(D_57d7e9c), -1.0f}};
