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

/* derived name: the type of FixCamera (registered by FUN_005fb1d0 at 0x5ffd23,
 * 0x160 bytes, parent BaseCamera) */
extern Type00503fb0 *D_580f2d8;

/* the constructor, inlined in the creator: the base's (0xafd2e0) out of line
 * with the index 2, the fields, the two followers at this file's VECTOR_W
 * (0x580f2e0: two qword loads, four dword stores each), then Init called
 * directly (0x61ad81) */
inline FixCamera::FixCamera(const Name &name)
    : Object016c7d08(name, 2), unknown60(0.0f, 0.0f, 0.0f, 0.0f), unknown70(0.0f, 0.0f, 0.0f, 0.0f),
      unknown80(70.0f), unknown90(0.0f), unknown94(0.6f), unknown98(3.0f), unknown9c(1.0f),
      target(0), unknowna8(5.0f), unknownac(100.0f), unknownb0(1.0f), unknownb4(10.0f),
      unknownb8(0.0f), unknownbc(180.0f), unknownc0(3.0f), unknownc4(2), flags(0), unknowncc(0),
      unknownd0(0.0f), unknownd4(0.0f), position(Float4A(VECTOR_W)), angles(Float4A(VECTOR_W))
{
    Init();
}

/* derived name: the creator of FixCamera, of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x160 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov
 * [0x59458a8], rax` at 0x61ac56) and the object constructed in place */
// NONMATCHING: 124/126 in a mini with leaf_0061ae60, leaf_0139e0d0, leaf_00cb65f0: the base clears each
// follower's speed unaligned (`vmovups [rbx+0x100]` at 0x61ad2d, `[rbx+0x140]`), here `vmovaps`. A plain
// Float4 speed gives the base's bytes here and loses FUN_0061bd60's aligned clear (`vmovaps [rbx+0x100]` at
// 0x61bdda, equal single-unit with Float4A): the lead is a clear of a Float4A member at 4-byte alignment.
Object016b9108 *FUN_0061ab50(void *, const Name &name)
{
    void *memory = operator new(sizeof(FixCamera));
    D_59458a4.lock();
    D_59458a8 = D_580f2d8;
    return new (memory) FixCamera(name);
}
