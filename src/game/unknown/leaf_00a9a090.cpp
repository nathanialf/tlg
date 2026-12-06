/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: an object of D_5829dd0's type, a locator (func_00ab26d0.cpp,
 * where the script function Ai2UpdateInterestLocator attaches a second
 * locator to a first with FUN_00a9a090): a scene node whose own fields from
 * +0x238 are the settings the attachment copies. Their meaning is not
 * traced. */
class Locator00ab1a60 : public Object016b85e0 /* derived name */
{
  public:
    int unknown238;    /* +0x238 */
    Name name23c;      /* +0x23c */
    int unknown240;    /* +0x240 */
    int unknown244;    /* +0x244 */
    Name name248;      /* +0x248 */
    Float4A vector250; /* +0x250 */
    Float4A vector260; /* +0x260 */
    int unknown270;    /* +0x270 */
    int unknown274;    /* +0x274 */
    Name name278;      /* +0x278 */
    int unknown27c;    /* +0x27c */
    int unknown280;    /* +0x280 */
};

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
