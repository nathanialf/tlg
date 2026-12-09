/* src/include/tlg_game_object016cb5f0.h: the class whose vtable is at 0x16cb5f0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB5F0_H
#define TLG_GAME_OBJECT016CB5F0_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_object016cb428.h"
#include "tlg_game_rotation.h"

/* derived names: an object of 0x1c0 bytes at +0x190 of PointingCamera
 * (tlg_game_pointingcamera.h), built in line by its constructor FUN_00690a30
 * (config/vtables.derived.base.txt). Its vtable holds the two slots of the
 * family of Object016cb3e8 (the shared empty destructor 0x1af750 and the
 * shared deleting one 0x21a00), and its first 0x80 bytes are cleared as that
 * class's with kind 0 (+0x10 to +0x7c), so it is built on it. Its own fields
 * from the constructor's stores; what they mean is not traced. The stores at
 * +0x174, +0x1a0 and +0x1bc follow the reads of VECTOR_W in the base (each
 * read may alias them, so they keep their order): the constructor's body. */
class Object016cb5f0 : public Object016cb3e8 /* derived name */
{
  public:
    /* the unit's VECTOR_W copied into each of the eight vectors at +0xf0 */
    Object016cb5f0()
        : unknown80(0.0f, 0.0f, 0.0f, 0.0f), unknown90(0.0f, 0.0f, 0.0f, 0.0f), unknownA0(1.0f),
          unknownB0(0.0f, 0.0f, 0.0f, 0.0f), unknownC0(0.0f, 0.0f, 0.0f, 0.0f), unknownD0(1.0f),
          unknownE0(0.0f, 0.0f, 0.0f, 0.0f)
    {
        for (int i = 0; i < 8; ++i)
            setLanes(unknownF0[i], VECTOR_W);
        unknown174 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        unknown1a0 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        unknown1bc = 0;
    }

  private:
    Float4A unknown80; /* +0x80 */
    Float4A unknown90; /* +0x90 */
    float unknownA0;   /* +0xa0: 1.0 from the constructor */
    Float4A unknownB0; /* +0xb0 */
    Float4A unknownC0; /* +0xc0 */
    float unknownD0;   /* +0xd0: 1.0 from the constructor */
    u8 paddingD4[0xc];
    Float4 unknownE0; /* +0xe0: `vmovups`, four-byte aligned */

  public:
    /* +0xf0: each VECTOR_W, lane by lane; the first the point PointingCamera's
     * FUN_00691620 sets */
    Vec4 unknownF0[8];

  private:
    u8 unknown170[0x4];
    Float4 unknown174; /* +0x174: zero (`vmovups`, four-byte aligned) */
    u8 unknown184[0x1c];
    Float4 unknown1a0; /* +0x1a0: `vmovups`, four-byte aligned */
    u8 unknown1b0[0xc];
    int unknown1bc; /* +0x1bc */
};

#endif
