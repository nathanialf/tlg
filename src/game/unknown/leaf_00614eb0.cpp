/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

extern Type00503fb0 *D_5946a58; /* derived name: the type of RigidBodyExt */

struct Owner00614eb0 { /* derived name */
    u8 unknown0[0x1068];
    Array05943280<Name> names; /* +0x1068 */
};

/* derived names: whether the body a detector stands on belongs to a node the
 * owner names. Called three times by FUN_00645d80 (0x64eebb, 0x64f41d,
 * 0x64f83d) with the owner read at +0x28 of the caller's object, and at 0x697577 and
 * 0x6979bc */
int FUN_00614eb0(const Owner00614eb0 *owner, const Object016cb318 *detector) /* derived name */
{
    if (!detector->hasPoint())
        return 0;
    const Object016b9108 *hit = detector->result().held.get();
    if (!hit || !hit->isKindOf(D_5946a58))
        return 0;
    const Object016b85e0 *node = static_cast<const RigidBodyExt *>(hit)->node;
    if (!node)
        return 0;
    for (unsigned i = 0; i < owner->names.size(); ++i)
        if (owner->names.at(i) == node->name210)
            return 1;
    return 0;
}
