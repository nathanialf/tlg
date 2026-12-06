/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a callback that passes the pointer at +0x40 of the object the
 * pointer at 0x5938c40 holds and its third argument to FUN_00c89850 and
 * returns 0. FUN_00c83870 registers it (lea at 0xc84586) through FUN_00d43e50
 * with the record at +0x38 of that object, the string "lua" and 3. Its first
 * two arguments are unused and not traced; the third is a script file's path
 * (leaf_00c89850.cpp reads the file and names its chunk by it). */
struct Member05938c40_40; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x40];
    Member05938c40_40 *unknown40;
};

extern Object05938c40 *D_5938c40;

void FUN_00c89850(Member05938c40_40 *member, const char *path); /* derived name */

int FUN_00c86230(void *, void *, const char *path) /* derived name */
{
    FUN_00c89850(D_5938c40->unknown40, path);
    return 0;
}
