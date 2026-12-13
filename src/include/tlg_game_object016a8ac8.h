/* src/include/tlg_game_object016a8ac8.h: the class whose vtable is at 0x016a8ac8 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016A8AC8_H
#define TLG_GAME_OBJECT016A8AC8_H

#include "tlg_game_object016b9108.h"
#include "tlg_lua_bindings.h"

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
     * intensity, the lights' colours black at zero, the spot light's
     * values one 16-byte vector store (0x366520 to 0x3666a2) */
    Object016a8ac8(const Name &name)
        : Object016b9108(name), eyeiris(255, 255, 255, 255, 1.0f),
          tapetum(255, 255, 255, 255, 1.0f), bloomOffset(0.0f), enableLight(0),
          pointLightColor(0, 0, 0, 255, 0.0f), pointAttenRad(10.0f),
          spotLightColor(0, 0, 0, 255, 0.0f), spotAttenRad(10.0f), spotPhi(90.0f),
          spotPhiFalloff(0.66f), shutRateMinOffs(0.0f), shutRateCurveVal(1.0f)
    {
    }

    virtual ~Object016a8ac8();

  private:
    Color00c8abb0 eyeiris;         /* +0x24 */
    Color00c8abb0 tapetum;         /* +0x2c */
    float bloomOffset;             /* +0x34 */
    int enableLight;               /* +0x38 */
    Color00c8abb0 pointLightColor; /* +0x3c */
    float pointAttenRad;           /* +0x44 */
    Color00c8abb0 spotLightColor;  /* +0x48 */
    float spotAttenRad;            /* +0x50 */
    float spotPhi;                 /* +0x54 */
    float spotPhiFalloff;          /* +0x58 */
    float shutRateMinOffs;         /* +0x5c */
    float shutRateCurveVal;        /* +0x60 */
};

#endif
