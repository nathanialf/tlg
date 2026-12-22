/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"

void FUN_0139a520(const Object016cfb98 *object, Entry016cfb98 *entry); /* derived name */
void FUN_0139a760(const Object016cfb98 *object, Entry016cfb98 *entry); /* derived name */
void FUN_0139a9a0(const Object016cfb98 *object, Entry016cfb98 *entry); /* derived name */
void FUN_0139abe0(const Object016cfb98 *object, Entry016cfb98 *entry); /* derived name */

/* derived name: slot 14 of the vtable at 0x16cfb98 and, through the thunk
 * 0x1397c00 (this - 0x40, the body inlined into it), the one slot of the base
 * at +0x40: the entries drawn anew by the kind at +0x94, each draw with a
 * fifth point and a period (FUN_0139a520 and its copies) */
void Object016cfb98::scatter()
{
    switch (kind) {
    case 0:
        scatterEach(FUN_0139a520);
        break;
    case 1:
        scatterEach(FUN_0139a760);
        break;
    case 2:
        scatterEach(FUN_0139a9a0);
        break;
    case 3:
        scatterEach(FUN_0139abe0);
        break;
    }
}
