/* src/include/tlg_game_object016cb5f0.h: the class whose vtable is at 0x16cb5f0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB5F0_H
#define TLG_GAME_OBJECT016CB5F0_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_object016cb428.h"
#include "tlg_game_rotation.h"

/* derived name: tlg_game_rotation.h's lanes() for the 16-byte aligned vector:
 * the constant's four lanes by value, built in the caller's storage, so each
 * 64-bit half of the constant is read right before its two 32-bit stores
 * (`mov rdx, [W]; mov [rbx+0x280], edx; shr rdx, 0x20; mov [rbx+0x284], edx;
 * mov rdx, [W+8]; ...` at 0x690b39, seven times) */
inline Float4A alignedLanes(const Vector4 &src) /* derived name */
{
    return Float4A(src.data());
}

/* derived names: an object of 0x170 bytes at +0x190 of PointingCamera
 * (tlg_game_pointingcamera.h), built in line by its constructor FUN_00690a30
 * (config/vtables.derived.base.txt). Its vtable holds the two slots of the
 * family of Object016cb3e8 (the shared empty destructor 0x1af750 and the
 * shared deleting one 0x21a00), and its first 0x80 bytes are cleared as that
 * class's with kind 0 (+0x10 to +0x7c), so it is built on it. Its own fields
 * from the constructor's stores; what they mean is not traced. It ends at
 * +0x170: PointingCamera's own registered fields start there ("mode" at
 * +0x300 of the camera). The vectors from +0xf0 are used one by one
 * (FUN_00691620: +0xf0, aligned moves; FUN_00691240: +0x110, +0x130, +0x150
 * with an aligned store at 0x691536, and the rotation at +0x160). */
class Object016cb5f0 : public Object016cb3e8 /* derived name */
{
  public:
    /* the unit's VECTOR_W copied into the seven vectors at +0xf0 and the
     * rotation after them */
    Object016cb5f0()
        : unknown80(0.0f, 0.0f, 0.0f, 0.0f), unknown90(0.0f, 0.0f, 0.0f, 0.0f), unknownA0(1.0f),
          unknownB0(0.0f, 0.0f, 0.0f, 0.0f), unknownC0(0.0f, 0.0f, 0.0f, 0.0f), unknownD0(1.0f),
          unknownE0(0.0f, 0.0f, 0.0f, 0.0f), unknownF0(alignedLanes(VECTOR_W)),
          unknown100(alignedLanes(VECTOR_W)), unknown110(alignedLanes(VECTOR_W)),
          unknown120(alignedLanes(VECTOR_W)), unknown130(alignedLanes(VECTOR_W)),
          unknown140(alignedLanes(VECTOR_W)), unknown150(alignedLanes(VECTOR_W)),
          unknown160(Float4A(VECTOR_W))
    {
    }

    u8 unknown7c[0x4]; /* +0x7c: not traced */
    Float4 unknown80;  /* +0x80: read and written lane by lane (0x691c46, 0x699e81) */
    Float4A unknown90; /* +0x90 */
    float unknownA0;   /* +0xa0: 1.0 from the constructor */
    Float4A unknownB0; /* +0xb0 */
    Float4A unknownC0; /* +0xc0 */
    float unknownD0;   /* +0xd0: 1.0 from the constructor */
    u8 paddingD4[0xc];
    Float4 unknownE0; /* +0xe0: `vmovups`, four-byte aligned */

  public:
    /* each VECTOR_W, lane by lane; the first the point PointingCamera's
     * FUN_00691620 sets */
    Float4A unknownF0;  /* +0xf0 */
    Float4A unknown100; /* +0x100 */
    Float4A unknown110; /* +0x110 */
    Float4A unknown120; /* +0x120 */
    Float4A unknown130; /* +0x130 */
    Float4A unknown140; /* +0x140 */
    Float4A unknown150; /* +0x150 */
    /* +0x160: a rotation (FUN_00691240 sets it from FUN_0020c3b0's as two
     * 64-bit halves, 0x691510 to 0x691558), the identity from the
     * constructor, both halves read before the first store (0x690c7b) */
    Quaternion unknown160;
};

#endif
