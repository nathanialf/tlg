/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record008e3510.h"

/* derived name: the record copied (FUN_008e3510, a jump), or with
 * `reversed` set copied backwards: each segment from its end the other
 * way (the count read once), the int at +0x18 and the count copied, the
 * two references and the two ints at +0x10 exchanged. Called by
 * FUN_00a036a0 and FUN_00a04750. */
void FUN_00a04500(Record008e3510 *self, const Record008e3510 *other,
                  int reversed) /* derived name */
{
    if (!reversed) {
        *self = *other;
        return;
    }
    const unsigned count = other->path.count;
    for (unsigned i = 0; i < count; ++i) {
        const Segment008e3510 &from = other->path.segments[i];
        Segment008e3510 &to = self->path.segments[i];
        to.x = from.x + from.dx * from.length;
        to.y = from.y + from.dy * from.length;
        to.z = from.z + from.dz * from.length;
        to.dx = -from.dx;
        to.dy = -from.dy;
        to.dz = -from.dz;
        to.length = from.length;
    }
    self->path.unknown8 = other->path.unknown8;
    self->path.count = count;
    self->first = other->second;
    self->second = other->first;
    self->path.first = other->path.second;
    self->path.second = other->path.first;
}
