/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fixcamera.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0061bfa0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_580f550(D_15cb5dd, false);
Name D_580f554(D_15cb5e6, false);

/* derived names: the rows FUN_0134ab60 makes of a rotation (its angles;
 * leaf_0061ae60.cpp), a point turned by a rotation
 * (tlg_game_mover0059d4e0.h); the target is moved to a point by
 * FUN_00c57c10 (tlg_game_object016b85e0.h) */
Float4A FUN_0134ab60(const Float4A &value);
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q);

/* derived names: slot 10 of FixCamera's vtable (its pointer at 0x16abf58),
 * written as a free function as the others (leaf_0061ae60.cpp): the camera
 * reset to the source's point and the angles of its rotation (both
 * followers set there at rest), the float at +0x400 copied; then, while bit
 * 0 of the flags is set, the record's target taken and moved to the point
 * set back by +0x98 along this file's VECTOR_Z turned by the rotation and
 * raised by +0x94 along VECTOR_Y; else no target. */
// NONMATCHING: equal single-unit (round 1204E), 5/123 in the whole module at the gate (land1215): 600 bytes for the
// base's 436: with the module's other units present a callee the base calls is inlined here; not looked at further
void FUN_0061bd60(FixCamera *self, const Source0061aeb0 *source)
{
    self->unknown60 = source->position;
    const Float4A angles = FUN_0134ab60(source->rotation);
    self->unknown70 = angles;
    self->unknown80 = source->unknown400;
    self->position.value = self->unknown60;
    self->position.target = self->unknown60;
    self->position.speed = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    self->angles.value = angles;
    self->angles.target = self->unknown70;
    self->angles.speed = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    if (!(self->flags & 1)) {
        self->target = 0;
        return;
    }
    self->target = self->cameras28->target210;
    if (self->target != 0) {
        const Vector4 &z = VECTOR_Z;
        const Vector4 &y = VECTOR_Y;
        const float back = self->unknown98;
        Float4A turned;
        const Float4A offset(-(lane(z.v, 0) * back), -(lane(z.v, 1) * back), -(lane(z.v, 2) * back),
                             lane(z.v, 3));
        FUN_01343bb0(&turned, offset, source->rotation);
        const float height = self->unknown94;
        const Float4A point(lane(y.v, 0) * height + turned.x + self->unknown60.x,
                            lane(y.v, 1) * height + turned.y + self->unknown60.y,
                            lane(y.v, 2) * height + turned.z + self->unknown60.z,
                            self->unknown60.w);
        FUN_00c57c10(self->target, &point);
    }
}
