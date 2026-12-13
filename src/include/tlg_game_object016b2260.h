/* src/include/tlg_game_object016b2260.h: the class whose vtable is at 0x16b2260 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016B2260_H
#define TLG_GAME_OBJECT016B2260_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b2260
 * (config/vtables.derived.base.txt, stored by FUN_00a54260), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Registered
 * "SpellBasicParameter" (0x88 bytes, regs FUN_00a54ad0 0xa570d5), every
 * field a float. */
class Object016b2260 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a54260: the vptr, then the values from
     * the constants at 0x14e5500, 0x153cd30 and 0x14e5520 and the
     * immediates (0xa5438c to 0xa543c0) */
    Object016b2260(const Name &name)
        : Object016b9108(name), NODE_MAX_ACC(10000.0f), NODE_MAX_VEL(10000.0f),
          NODE_ROT_VEL_REDUCTION(0.99f), NODE_VEL_REDUCTION(0.98f), NODE_MAX_INITIAL_VEL(200.0f),
          NODE_ROT_CONSTANT(0.5f), NODE_RANDOM_FORCE_SCALE(300.0f),
          NODE_RANDOM_SIZE_SCALE_MIN(0.9f), NODE_LIFE_TIME(30.0f), NODE_LIFE_TIME_MARGIN(10.0f),
          ARM_CUTTING_DISTANCE(140.0f), ARM_CUTTING_ANGLE(50.0f),
          ARM_OSCILATION_ANIMATION_SCALE(1.5f), ARM_OSCILATION_ANIMATION_FREQ(60.0f),
          ARM_OSCILATION_ANIMATION_REDUCTION(8.0f), ARM_RANDOM_AREA(36.0f),
          ARM_RANDOM_UPDATE_TPS(30.0f), CONNECTION_INTERACTION_CONST(5.0f), ARM_ROT_CONST(0.1f),
          OUTSIDE_REPULSIVE_MARGIN(50.0f), OUTSIDE_REPULSIVE_SCALE(1000.0f),
          OUTSIDE_ARM_MARGIN(10.0f), WIND_FORCE_APPLIED_SCALE(100.0f), WIND_FORCE_MAX(100.0f)
    {
    }

    virtual ~Object016b2260();

  private:
    float NODE_MAX_ACC;                       /* +0x24: registered */
    float NODE_MAX_VEL;                       /* +0x28: registered */
    float NODE_ROT_VEL_REDUCTION;             /* +0x2c: registered */
    float NODE_VEL_REDUCTION;                 /* +0x30: registered */
    float NODE_MAX_INITIAL_VEL;               /* +0x34: registered */
    float NODE_ROT_CONSTANT;                  /* +0x38: registered */
    float NODE_RANDOM_FORCE_SCALE;            /* +0x3c: registered */
    float NODE_RANDOM_SIZE_SCALE_MIN;         /* +0x40: registered */
    float NODE_LIFE_TIME;                     /* +0x44: registered */
    float NODE_LIFE_TIME_MARGIN;              /* +0x48: registered */
    float ARM_CUTTING_DISTANCE;               /* +0x4c: registered */
    float ARM_CUTTING_ANGLE;                  /* +0x50: registered */
    float ARM_OSCILATION_ANIMATION_SCALE;     /* +0x54: registered */
    float ARM_OSCILATION_ANIMATION_FREQ;      /* +0x58: registered */
    float ARM_OSCILATION_ANIMATION_REDUCTION; /* +0x5c: registered */
    float ARM_RANDOM_AREA;                    /* +0x60: registered */
    float ARM_RANDOM_UPDATE_TPS;              /* +0x64: registered */
    float CONNECTION_INTERACTION_CONST;       /* +0x68: registered */
    float ARM_ROT_CONST;                      /* +0x6c: registered */
    float OUTSIDE_REPULSIVE_MARGIN;           /* +0x70: registered */
    float OUTSIDE_REPULSIVE_SCALE;            /* +0x74: registered */
    float OUTSIDE_ARM_MARGIN;                 /* +0x78: registered */
    float WIND_FORCE_APPLIED_SCALE;           /* +0x7c: registered */
    float WIND_FORCE_MAX;                     /* +0x80: registered */
    u8 unknown84[0x4];                        /* not traced */
};

#endif
