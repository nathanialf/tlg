/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be610.h"

/* derived names: the object whose +0x370 holds the new Object016be610; not
 * traced further */
struct Owner00e992b0 /* derived name */
{
    u8 unknown0[0x370];
    Object016be610 *object370; /* +0x370 */
};

/* derived name: makes the object, keeps it at +0x370 of the owner and
 * calls FUN_00ea4f80 on it (a tail call) */
void FUN_00e992b0(Owner00e992b0 *owner)
{
    Object016be610 *object = new Object016be610;
    owner->object370 = object;
    object->FUN_00ea4f80();
}
