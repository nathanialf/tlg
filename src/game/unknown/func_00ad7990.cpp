/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: FUN_00ad7990 is this file's static initializer. Among its
 * objects are the empty name D_582d0ec (read at 0xad6c20 and on) and a list
 * of six values with names ended by -1 and a copy of the empty name, which
 * the array destructor the compiler writes for it (0xad8040) destroys. What
 * reads the list is not traced. */

// NONMATCHING: only the empty name and the first list are written (the initializer FUN_00ad7990,
// 0x524 bytes, also builds the vector constants, the file's other names and a list of three
// 64-byte records destroyed by FUN_00ad81f0, not written here).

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
