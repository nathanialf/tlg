/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_trophies057c9390.h"
#include "tlg_game_name.h"

struct Object00a932b0 { /* derived name: the object at 0x57c9390 */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object00a932b0 *D_57c9390;

/* the eight names the tracker counts, the base's own table, and the
 * tracker's name for them, the base's own string */
extern Name D_58296a0[8];
extern const char D_15a3da5[26];

/* derived name: each of the eight names equal to the given one is reported
 * to the tracker by its index (FUN_00a1cb50), the table read again after a
 * report, with the perpetual data's "condorTouched"; called by FUN_003fd0a0 */
void FUN_00a932b0(const Name &name)
{
    for (int i = 0; i < 8; ++i) {
        if (D_58296a0[i] == name)
            FUN_00a1cb50(&D_57c9390->unknown108->PerpetualData.get()->condorTouched, i, D_15a3da5);
    }
}
