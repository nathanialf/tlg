/* src/include/tlg_game_object016d26a0.h: the class whose vtable is at 0x16d26a0 (game region;
 * docs/TARGETS.md). The field names are the registration's; any other name is derived. */
#ifndef TLG_GAME_OBJECT016D26A0_H
#define TLG_GAME_OBJECT016D26A0_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16d26a0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00d77fc0),
 * WindType by its registration (0x598a050: 0xa0 bytes, FUN_00d781a0): its
 * slots 2 to 4 are the base's. */
class Object016d26a0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d77fc0 (0xd780cd to 0xd78160): the
     * values (intensity and turbulence left alone), then the time to the
     * next change drawn between the two interval ends: `rand` converted,
     * times -2^-29 and plus 5 (0x14d9df4, 0x14d9df8: the ends' difference
     * over RAND_MAX folded) */
    Object016d26a0(const Name &name)
        : Object016b9108(name), intervalMin(3.0f), intervalMax(5.0f), falloffF(2.0f),
          falloffB(2.0f), interpolation(1.0f), wave1scale(1.0f), wave1cyclescale{1.0f, 1.0f},
          wave1scrollSpeed{1.0f, 1.0f}, wave2scale(1.0f), wave2cyclescale{1.0f, 1.0f},
          wave2scrollSpeed{1.0f, 1.0f}, moveVector(0.0f, 0.0f, 6.0f, 1.0f), wireColor(0xffffffff),
          unknown88(1.0f), graphSize{10.0f, 2.0f}, graphPartition{40.0f, 10.0f}
    {
        timer = intervalMax - (intervalMax - intervalMin) / RAND_MAX * rand();
    }

    virtual ~Object016d26a0() {}

  private:
    float intervalMin;         /* +0x24 */
    float intervalMax;         /* +0x28 */
    float intensity;           /* +0x2c: not stored by the constructor */
    float turbulence;          /* +0x30: not stored by the constructor */
    float falloffF;            /* +0x34 */
    float falloffB;            /* +0x38 */
    float interpolation;       /* +0x3c */
    float wave1scale;          /* +0x40 */
    float wave1cyclescale[2];  /* +0x44 (record kind 5) */
    float wave1scrollSpeed[2]; /* +0x4c */
    float wave2scale;          /* +0x54 */
    float wave2cyclescale[2];  /* +0x58 */
    float wave2scrollSpeed[2]; /* +0x60 */
    u8 unknown68[0x8];
    Float4 moveVector; /* +0x70 */
    float timer;       /* +0x80: not registered; derived name */
    u32 wireColor;     /* +0x84 (record kind 9) */
    float unknown88;   /* +0x88: 1 from the constructor, not registered */
    u8 unknown8c[0x4];
    float graphSize[2];      /* +0x90 */
    float graphPartition[2]; /* +0x98 */
};

#endif
