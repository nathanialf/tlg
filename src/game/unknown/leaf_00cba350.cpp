/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_type.h"

/* derived names: called by FUN_00cb8ac0 and by itself: a type's listeners told of an
 * object made from another: the parent type's first, then the type's own at
 * +0x18, when present (slot 6, a tail call). */
void FUN_00cba350(Type00503fb0 *type, Object016b9108 *source,
                  Object016b9108 *made) /* derived name */
{
    if (type->parent)
        FUN_00cba350(type->parent, source, made);
    if (type->listener)
        type->listener->copied(source, made);
}
