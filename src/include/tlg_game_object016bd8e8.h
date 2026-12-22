/* src/include/tlg_game_object016bd8e8.h: the class whose vtable is at
 * 0x16bd8e8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD8E8_H
#define TLG_GAME_OBJECT016BD8E8_H

#include "tlg_game_effectrenderer.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_name.h"
#include "tlg_game_shared.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16bd8e8
 * (config/vtables.derived.base.txt, stored by FUN_00e56c10), over
 * its registered parent EffectRenderer: the type registered as
 * "AntennaEffect" (FUN_00e53e00 at 0xe56a63, 0x990 bytes; the names without
 * a derived mark are the registration's), a
 * shared object at +0x4d0 and sixteen names from +0x944. Its complete
 * destructor (0xe56e40; the deleting one 0xe56ef0) releases the names last
 * to first, drops the shared object, then runs the node's as a tail call.
 * The destructor is the class's key function, so leaf_00e56e40.cpp emits
 * the vtable. */
class Object016bd8e8 : public EffectRenderer /* derived name */
{
  public:
    Object016bd8e8(const Name &name);
    virtual ~Object016bd8e8();

  private:
    u8 unknown240[0x70];                    /* +0x240: zero from the constructor */
    Vec4 unknown2b0;                        /* +0x2b0: zero again once the buffer is made */
    u8 unknown2c0[0x210];                   /* +0x2c0: zero from the constructor */
    SharedRef00901550<JsUnknown> shared4d0; /* +0x4d0: a buffer of 0x290 bytes */
    u8 unknown4d8[0x8]; /* +0x4d8: not stored by the constructor or the destructor */
    /* set lane by lane in the constructor's body: the four of +0x4e0 stored
     * as one vector, +0x4f0 and +0x4f4 apart, then four vectors from +0x4f8
     * (0xe56cdc to 0xe56d14) */
    Float4A primaryWave;              /* +0x4e0 */
    Float4A primaryLuminosity;        /* +0x4f0 */
    Float4A wave;                     /* +0x500 */
    Float4A damping;                  /* +0x510 */
    Float4A luminosity;               /* +0x520 */
    Float4A screenDistort;            /* +0x530 */
    Float4A unknown540;               /* +0x540 */
    Float4A unknown550[16];           /* +0x550: (0, 0, 0, 1) each */
    Float4A sourcesPos[16];           /* +0x650: (0, 0, 0, 1) each */
    Float4A sourcesAttr[16];          /* +0x750: zero each */
    float unknown850[16];             /* +0x850 */
    float unknown890[16];             /* +0x890 */
    Color00c8abb0 color;              /* +0x8d0 */
    float depthFadeLength;            /* +0x8d8 */
    float primaryWaveRenderIntensity; /* +0x8dc */
    float unknown8e0[16];             /* +0x8e0: 1e9 each */
    int unknown920;                   /* +0x920 */
    float interval;                   /* +0x924 */
    float waveLifeTime;               /* +0x928 */
    float fadeout;                    /* +0x92c */
    int primarySourceIndex;           /* +0x930 */
    float threshold;                  /* +0x934 */
    int unknown938;                   /* +0x938 */
    int primaryDepthTest;             /* +0x93c */
    int depthTest;                    /* +0x940 */
    Name locators[16];                /* +0x944 */
};

static_assert(sizeof(Object016bd8e8) == 0x990, "Object016bd8e8");

#endif
