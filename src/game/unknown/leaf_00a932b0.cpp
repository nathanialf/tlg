/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: the trophy tracker at +0x100 of the record at +0x30 of the
 * record at +0x108 of the object the pointer at 0x57c9390 holds (the
 * tracker FUN_00a1cb50 takes; 0x1b3120 passes the one at +0x98) */
struct Tracker00a1cb50 { /* derived name */
    u8 unknown0[1];      /* its size is not traced */
};

struct Record00a932b0_108_30 { /* derived name */
    u8 unknown0[0x100];
    Tracker00a1cb50 unknown100; /* +0x100 */
};

struct Member00a932b0_108 { /* derived name */
    u8 unknown0[0x30];
    Record00a932b0_108_30 *unknown30;
};

struct Object00a932b0 { /* derived name: the object at 0x57c9390 */
    u8 unknown0[0x108];
    Member00a932b0_108 *unknown108;
};

extern Object00a932b0 *D_57c9390;

void FUN_00a1cb50(Tracker00a1cb50 *tracker, int value, const char *name); /* derived name */

/* the eight names the tracker counts, the base's own table, and the
 * tracker's name for them, the base's own string */
extern Name D_58296a0[8];
extern const char D_15a3da5[26];

/* derived name: each of the eight names equal to the given one is reported
 * to the tracker by its index (FUN_00a1cb50), the table read again after a
 * report; called by FUN_003fd0a0 */
void FUN_00a932b0(const Name &name)
{
    for (int i = 0; i < 8; ++i) {
        if (D_58296a0[i] == name)
            FUN_00a1cb50(&D_57c9390->unknown108->unknown30->unknown100, i, D_15a3da5);
    }
}
