/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_animationcamera.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00afd100 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5830fa0(D_15cb5dd, false);
Name D_5830fa4(D_15cb5e6, false);

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5830d20]; mov [0x59458a8], rax` before the
 * constructor's call at 0xafa3e0); registered as "AnimationCamera" */
extern Type059458a8 *D_5830d20;

/* derived name: the zero vector of float4_points.cpp */
extern const Float4A FLOAT4A_ZERO;

/* AnimationCamera's constructor (tlg_game_animationcamera.h): Object016c7d08
 * with index 4 (0xafd2e0, out of line), the members in their order, the
 * view at +0xa0 set and the one at +0x60 copied from it, the rest in the
 * base's store order (0xafa423 to 0xafa542), bit 0 of +0x34 set, then
 * slot 5, Init (a direct call: 0xafa54d). Equal in a module with leaf_00afa590.cpp, leaf_0139e0d0.cpp and
 * float4_points.cpp (round 1852E): the zero at +0xa0 is a copy of
 * FLOAT4A_ZERO, a memcpy until the link evaluates that constant's
 * initialiser, so the stores before it are merged and placed first (+0x1a0,
 * +0x1b8) and the copy becomes a store of zero in place, then the copies to
 * +0x60, +0xe0 and +0x170 from it (0xafa48e to 0xafa4fe). */
inline AnimationCamera::AnimationCamera(const Name &name)
    : Object016c7d08(name, 4), interpIn(0.0f), interpOut(0.0f), interpCam(0.0f), unknown13c(0.0f),
      rodPitch(0.0f), rodYaw(0.0f), JointNext(0), unknown154(0), unknown15c(-1), unknown160(-1),
      unknown1b0(0), unknown1c0(0), unknown1c8(0)
{
    view60.unknown0 = viewA0.unknown0 = FLOAT4A_ZERO;
    view60.unknown20 = viewA0.unknown20 = 70.0f;
    view60.unknown24 = viewA0.unknown24 = 2.0f;
    view60.unknown30 = viewA0.unknown30 = Float4A(1.2f, 30.0f, 2.0f, 1.0f);
    viewE0.unknown0 = viewA0.unknown0;
    viewE0.unknown20 = 0.0f;
    viewE0.unknown24 = 0.0f;
    unknown170 = viewA0.unknown0;
    viewE0.unknown30 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    inputEuler = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown180 = VECTOR_W;
    unknown190 = 0.0f;
    unknown194 = 0.0f;
    unknown198 = 0.3f;
    unknown34 |= 1;
    Init();
}

/* derived name: the creator of AnimationCamera, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x1d0 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place */
Object016b9108 *FUN_00afa2f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(AnimationCamera));
    D_59458a4.lock();
    D_59458a8 = D_5830d20;
    return new (memory) AnimationCamera(name);
}
