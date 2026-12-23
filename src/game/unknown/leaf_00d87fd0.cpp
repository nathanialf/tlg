/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a name for a new object made from a path: the path's file
 * name (what follows its last '/'), cut before "_ibuf", then "_<number>"
 * and the suffix, the number 0, 100, 200 and on until no object this
 * thread may use is named so. Written into the buffer. FUN_00c2edd0's body byte for byte
 * (leaf_00c2edd0.cpp), a copy of its own in another unit; four callers, in
 * FUN_00d866e0 and FUN_00d87cc0. */
void FUN_00d87fd0(char *name, const char *path, const char *suffix) /* derived name */
{
    const Object016b9108 *object;
    int number = 0;
    do {
        if (strchr(path, '/'))
            for (const char *slash = path; slash; slash = strchr(path, '/'))
                path = slash + 1;
        strcpy(name, path);
        if (char *mark = strstr(name, "_ibuf"))
            *mark = 0;
        char text[64];
        sprintf(text, "_%d", number);
        strcat(name, text);
        strcat(name, suffix);
        const Name made(Name::intern(name));
        const Object016b9108 *named =
            static_cast<const Object016b9108 *>(D_17ac870[made.index].record18);
        object = named && ((named->flags16 & 4) || threadMayUse()) ? named : 0;
        number += 100;
    } while (object);
}
