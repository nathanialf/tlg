/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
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
    self->pos = source->position;
    const Float4A angles = FUN_0134ab60(source->rotation);
    self->rot = angles;
    self->fov = source->unknown400;
    self->position.value = self->pos;
    self->position.target = self->pos;
    self->position.speed = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    self->angles.value = angles;
    self->angles.target = self->rot;
    self->angles.speed = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    if (!(self->flags & 1)) {
        self->target = 0;
        return;
    }
    self->target = self->cameras28->target210;
    if (self->target != 0) {
        const Vector4 &z = VECTOR_Z;
        const Vector4 &y = VECTOR_Y;
        const float back = self->targetOfs.z;
        Float4A turned;
        const Float4A offset(-(lane(z.v, 0) * back), -(lane(z.v, 1) * back), -(lane(z.v, 2) * back),
                             lane(z.v, 3));
        FUN_01343bb0(&turned, offset, source->rotation);
        const float height = self->targetOfs.y;
        const Float4A point(lane(y.v, 0) * height + turned.x + self->pos.x,
                            lane(y.v, 1) * height + turned.y + self->pos.y,
                            lane(y.v, 2) * height + turned.z + self->pos.z, self->pos.w);
        FUN_00c57c10(self->target, &point);
    }
}

/* the record of the type "FixCamera" (regs.txt: 0x580f2d8), left for the
 * root's constructor (`mov rax, [0x580f2d8]; mov [0x59458a8], rax` at
 * 0x61ac40) */
extern Type059458a8 *D_580f2d8;

/* inlined in the creator FUN_0061ab50: BaseCamera's constructor with index 2
 * (0xafd2e0, out of line), the vptr, the members in their order (fov 70,
 * targetOfs (0, 0.6, 3, 1), the speeds and times (5, 100, 1, 10) from one
 * 16-byte constant each, rotSpd 180, filterCheckRadius 3, filter 2), the two
 * followers at rest at this file's VECTOR_W (its two halves stored as four
 * words each, 0x61acfd..0x61ad6f), then slot 5, Init (a direct call:
 * 0x61ad81) */
inline FixCamera::FixCamera(const Name &name)
    : Object016c7d08(name, 2), pos(0.0f, 0.0f, 0.0f, 0.0f), rot(0.0f, 0.0f, 0.0f, 0.0f), fov(70.0f),
      targetOfs(0.0f, 0.6f, 3.0f, 1.0f), target(0), moveSpd0(5.0f), moveSpd1(100.0f),
      moveTime0(1.0f), moveTime1(10.0f), unknownb8(0.0f), rotSpd(180.0f), filterCheckRadius(3.0f),
      filter(2), flags(0), controllerId(0), posOmega(0.0f), rotOmega(0.0f), position(VECTOR_W),
      angles(VECTOR_W)
{
    Init();
}

/* derived name: the creator of FixCamera (the creator shape: the first
 * argument is not used): its 0x160 bytes allocated, the creation lock
 * taken, the type's record left, and the object constructed in place */
// NONMATCHING: 124/126 in the mini {this, leaf_00afd410, leaf_0061ae60, leaf_0139e0d0, leaf_00cb65f0}
// (606 B both): the followers' speed (+0x100, +0x140) zeroed with `vmovaps` where the base's constructor
// stores it unaligned (`vmovups` at 0x61ad2d, 0x61ad6f); with speed a Float4 the creator is equal, but
// FUN_0061bd60's reset stores the same fields aligned (`vmovaps` at 0x61bdda, 0x61bdfc), so the member
// is 16-aligned and the constructor's zero reaches it through something of lower alignment (not found).
Object016b9108 *FUN_0061ab50(void *, const Name &name)
{
    void *memory = operator new(sizeof(FixCamera));
    D_59458a4.lock();
    D_59458a8 = D_580f2d8;
    return new (memory) FixCamera(name);
}
