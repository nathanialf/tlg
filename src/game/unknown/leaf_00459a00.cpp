/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00459a00.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: FUN_0044e770 (4714 bytes) works out the point the object
 * goes to from its position; not written */
Float4 FUN_0044e770(Object00459a00 *self, const Float4 &position, u8 *unknown270,
                    Source00459a00 *source);

/* derived name: whether the mesh finds a point: false without the mesh at
 * +0x228; else an Object0134a810 made from the point given, (0.01, 2, 0.01,
 * 1) and the point at +0x110 is handed to FUN_00912740, and the answer is
 * whether its int at +0x44 is not zero. In line in FUN_0044e520 (0x44e67c to
 * 0x44e728) and called by FUN_00ac7c90 (0xac7d11), another file's. */
bool FUN_00441580(Object00459a00 *self, const Float4A &point) /* derived name */
{
    if (Mesh00912740 *mesh = self->mesh) {
        const Float4A extent(0.01f, 2.0f, 0.01f, 1.0f);
        Object0134a810 query(point, extent, &self->point110);
        FUN_00912740(mesh, &query);
        return query.unknown44Value() != 0;
    }
    return false;
}

/* derived name: the target set from the object where it stands: the nine
 * values' defaults, the object's position and direction (and the opposite
 * direction), no names, and whether the mesh finds the position
 * (FUN_00441580, in line in the base). */
void FUN_0044e520(Object00459a00 *self) /* derived name */
{
    Target00459a00 *target = self->target;
    target->unknown70 = 0.0f;
    target->unknown74 = 0.0f;
    target->unknown78 = 0.1f;
    target->unknown7c = 360.0f;
    target->unknown80 = 0.0f;
    target->unknown84 = 0.1f;
    target->unknown88 = 360.0f;
    target->unknown8c = 180.0f;
    target->unknown90 = 1;
    target->position50 = self->position50;
    target->opposite60.set(-self->direction70.x, -self->direction70.y, -self->direction70.z,
                           self->direction70.w);
    target->position30 = self->position50;
    target->direction40 = self->direction70;
    target->name94.release();
    target->name98.release();
    target->name9c.release();
    target->unknowna0 = 0;
    target->founda4 = FUN_00441580(self, self->position50);
    target->unknowna8 = 0;
    target->unknownac = 0;
}

/* derived names: whether the object has arrived (called twice by
 * FUN_0044f9e0): a source of kind 0x14 sets the target at once; otherwise
 * the point to go to is within 2 of the position in height and within the
 * source's reach (1 with none) across. */
bool FUN_00459a00(Object00459a00 *self) /* derived name */
{
    Source00459a00 *source = self->source;
    if (source && source->kind == 0x14) {
        FUN_0044e520(self);
        self->target->unknown8c = self->source->unknown24;
        return true;
    }
    const Float4 position = self->position;
    const Float4 goal = FUN_0044e770(self, position, self->unknown270, source);
    const float reach = self->source ? self->source->reach : 1.0f;
    const float dy = position.y - goal.y;
    if (dy > 2.0f || dy < -2.0f)
        return false;
    const float dx = goal.x - position.x;
    const float dz = goal.z - position.z;
    return sqrtf(dx * dx + dz * dz) <= reach;
}
