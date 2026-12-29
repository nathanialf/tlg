/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0888.h"
#include "tlg_game_object016b06b0.h"

/* derived name: each object of an Object016b06b0 shown under its name with
 * the flags of the matching object of another (the first's with 0x20 added),
 * where both have one. The first argument is not read. */
void FUN_008f2bc0(void *owner, const Object016b06b0 *from, Object016b06b0 *to) /* derived name */
{
    if (!from || !to)
        return;
    const Object016b54b8 *source = from->held40.get();
    Object016b54b8 *target;
    if (source && (target = to->held40.get()))
        target->show(source->unknown5c | 0x20, to->name);
    source = from->held48.get();
    if (source && (target = to->held48.get()))
        target->show(source->unknown5c, to->name);
}
