/* src/include/tlg_game_locator00ab1a60.h: the locator, an object of
 * D_5829dd0's type (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_LOCATOR00AB1A60_H
#define TLG_GAME_LOCATOR00AB1A60_H

#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: an object of D_5829dd0's type, a locator (func_00ab26d0.cpp,
 * where the script function Ai2UpdateInterestLocator attaches a second
 * locator to a first with FUN_00a9a090): a scene node whose own fields from
 * +0x238 are the settings the attachment copies (FUN_00a9a090) and
 * resetSettings puts back. Their meaning is not traced. */
class Locator00ab1a60 : public Object016b85e0 /* derived name */
{
  public:
    /* the settings from +0x23c back to their defaults: the name at
     * 0x5829de8, both vectors the file's VECTOR_W, the names empty, -1 at
     * +0x27c (func_00a9ac20.cpp; inlined in FUN_00ab1d60) */
    void resetSettings(); /* derived name */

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

static_assert(__builtin_offsetof(Locator00ab1a60, unknown238) == 0x238, "the settings' offset");
static_assert(__builtin_offsetof(Locator00ab1a60, unknown280) == 0x280,
              "the last setting's offset");

#endif
