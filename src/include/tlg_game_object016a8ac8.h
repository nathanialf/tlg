/* src/include/tlg_game_object016a8ac8.h: the class whose vtable is at 0x016a8ac8 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016A8AC8_H
#define TLG_GAME_OBJECT016A8AC8_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_color0134a530.h"

/* derived names: the class whose vtable is at 0x16a8ac8
 * (config/vtables.derived.base.txt, stored by FUN_00366520), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Registered
 * "CondorEyeColor" (0x68 bytes, regs FUN_002370b0 0x25c8bd): the eye's two
 * colours, a bloom offset, a point light and a spot light, and the shut
 * rate's curve. */
class Object016a8ac8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00366520: the eye's colours white at full
     * intensity, the bloom offset and the lights' switch zero, then in the
     * body the lights' colours black at zero (each a colour made and
     * assigned: two words, 0x366670 and 0x36667e), the point light's radius
     * after the spot light's colour (0x36668c), the spot light's values one
     * 16-byte vector store (0x366520 to 0x3666a2) */
    Object016a8ac8(const Name &name)
        : Object016b9108(name), eyeiris(0xffffffff, 1.0f), tapetum(0xffffffff, 1.0f),
          bloomOffset(0.0f), enableLight(0)
    {
        pointLightColor = Value0134a530(0xff000000, 0.0f);
        spotLightColor = Value0134a530(0xff000000, 0.0f);
        pointAttenRad = 10.0f;
        spotAttenRad = 10.0f;
        spotPhi = 90.0f;
        spotPhiFalloff = 0.66f;
        shutRateMinOffs = 0.0f;
        shutRateCurveVal = 1.0f;
    }

    virtual ~Object016a8ac8();

    /* set by CondorEyeControl's constructor on the one it makes
     * (Object016a8a90, 0x3613ed to 0x361411) */
    Value0134a530 eyeiris;         /* +0x24 */
    Value0134a530 tapetum;         /* +0x2c */
    float bloomOffset;             /* +0x34 */
    int enableLight;               /* +0x38 */
    Value0134a530 pointLightColor; /* +0x3c */
    float pointAttenRad;           /* +0x44 */
    Value0134a530 spotLightColor;  /* +0x48 */
    float spotAttenRad;            /* +0x50 */
    float spotPhi;                 /* +0x54 */
    float spotPhiFalloff;          /* +0x58 */
    float shutRateMinOffs;         /* +0x5c */
    float shutRateCurveVal;        /* +0x60 */
};

#endif
