/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_simd.h"

/* derived names: FUN_00ad7990 is this file's static initializer. Among its
 * objects are the empty name D_582d0ec (read at 0xad6c20 and on) and a list
 * of six values with names ended by -1 and a copy of the empty name, which
 * the array destructor the compiler writes for it (0xad8040) destroys. What
 * reads the list is not traced. A second list of three 64-byte entries
 * (read at 0xad72f6) is destroyed the same way by 0xad81f0. */

// NONMATCHING: only the empty name and the two lists are written (the initializer FUN_00ad7990,
// 0x524 bytes, also builds the vector constants and the file's other names).

extern const char D_15a8ded[11];
extern const char D_15a8df8[17];
extern const char D_15a8e09[16];
extern const char D_15a8e19[11];
extern const char D_15a8e24[16];
extern const char D_15a8e34[6];

/* a value with a name */
struct Valued00ad7990 { /* derived name */
    int value;          /* +0x0 */
    Name name;          /* +0x4 */
};

static Name D_582d0ec; /* derived name */

/* destroyed by FUN_00ad8040 */
static Valued00ad7990 D_582d0f0[] = {{0, Name(D_15a8ded, false)}, {2, Name(D_15a8df8, false)},
                                     {3, Name(D_15a8e09, false)}, {4, Name(D_15a8e19, false)},
                                     {6, Name(D_15a8e24, false)}, {7, Name(D_15a8e34, false)},
                                     {-1, Name(D_582d0ec)}};

extern const char D_15a8e3a[22];
extern const char D_15a8e50[22];

/* an entry of the second list: a value, a name, a kind, a direction and five
 * more values (the last an angle in degrees, 180 or 45); 64 bytes, the
 * direction 16-byte aligned. The fields' meaning is not traced. */
struct Entry00ad81f0 { /* derived name */
    int value;         /* +0x0 */
    Name name;         /* +0x4 */
    int kind;          /* +0x8 */
    Vec4 direction;    /* +0x10 */
    float values[5];   /* +0x20 */
};

/* destroyed by FUN_00ad81f0, ended by -1 and a copy of the empty name like
 * the first */
static Entry00ad81f0 D_582d130[] = {
    {1, Name(D_15a8e3a, false), 3, {0.0f, -1.0f, 0.0f, 1.0f}, {1.0f, 2.5f, 1.0f, 1.0f, 180.0f}},
    {5, Name(D_15a8e50, false), 2, {0.0f, 0.5f, -0.5f, 1.0f}, {2.5f, 2.5f, 5.0f, 1.0f, 45.0f}},
    {-1, Name(D_582d0ec), 3, {0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f, 180.0f}},
};
