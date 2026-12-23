/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object013b3a80.h"

/* the six names of the function's static list, the base's own strings */
extern const char D_15b6d8e[16];
extern const char D_15b6d9e[15];
extern const char D_15b6dad[15];
extern const char D_15b6dbc[14];
extern const char D_15b6dca[19];
extern const char D_15b6ddd[15];

/* FUN_00c32940, slot 17 of the base's vtable (0x16c8128): the game's set-up
 * (0x3f3a bytes); at 0xc33d91 it builds a guarded static list of six names
 * (literal, at 0x5948a30, guard 0x5948a20). The list's compiler-written
 * destructor is FUN_00d459f0 (registered at 0xc33eb9), which releases the
 * names from the last to the first. The derived class's own slot 17
 * (FUN_00cff180) calls it and tests its answer at 0xcff6dd. */
// NONMATCHING: only the static list is written; the rest of the function is not (round 995B)
int Object00c324b0::slot17()
{
    static const Name D_5948a30[] = {Name(D_15b6d8e), Name(D_15b6d9e), Name(D_15b6dad),
                                     Name(D_15b6dbc), Name(D_15b6dca), Name(D_15b6ddd)};
    return 1;
}
