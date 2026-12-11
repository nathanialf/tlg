/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b1c18.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;
extern const char D_158acee[9]; /* "GameOver" */

/* derived names: a condition FUN_00640dc0 registers under "IsGameOver" (lea
 * at 0x641bbe, as leaf_00645980.cpp's): whether the state's name is the one
 * "GameOver" looks up (interned as a copy: `xor ecx, ecx`); the state's
 * name, the game progress's "Scene" (+0x28 of the record at +0x38 of the
 * save record), is handed out by value (the copy's `lock inc` before the
 * name it is compared with is made); the two names released before the
 * compare's result is formed */
bool FUN_006459b0() /* derived name */
{
    return D_57c9390->unknown108->GameProgress.get()->scene() == Name(D_158acee, false);
}
