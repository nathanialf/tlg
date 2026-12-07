/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_locator00ab1a60.h"

/* FUN_00a9a090: the locator takes the parent's settings, field by field in
 * their order (each Name by its assignment, the vectors by aligned 16-byte
 * moves) */
void FUN_00a9a090(Locator00ab1a60 *locator, Locator00ab1a60 *parent) /* derived name */
{
    locator->unknown238 = parent->unknown238;
    locator->name23c = parent->name23c;
    locator->unknown240 = parent->unknown240;
    locator->unknown244 = parent->unknown244;
    locator->name248 = parent->name248;
    locator->vector250 = parent->vector250;
    locator->vector260 = parent->vector260;
    locator->unknown270 = parent->unknown270;
    locator->unknown274 = parent->unknown274;
    locator->name278 = parent->name278;
    locator->unknown27c = parent->unknown27c;
    locator->unknown280 = parent->unknown280;
}
