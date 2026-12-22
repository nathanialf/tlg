/* src/include/tlg_game_object016a8b90.h: the class whose vtable is at 0x16a8b90
 * (game region; docs/TARGETS.md), the registered "CondorTailLightControl".
 * The names of its registered fields are the registration's; every other
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016A8B90_H
#define TLG_GAME_OBJECT016A8B90_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_object016b87c8.h"
#include "tlg_game_object016b9108_inline.h"

/* derived names: the class whose vtable is at 0x16a8b90
 * (config/vtables.derived.base.txt, stored by FUN_0036af00 FUN_0036b650), derived from
 * Object016b9108: its slots 2 to 4 are the base's.
 * The creator FUN_0036ada0 allocates 0xc0 bytes (`mov edi, 0xc0` before operator new). */
class Object016a8b90 : public Object016b9108 /* derived name */
{
  public:
    Object016a8b90(const Name &name); /* FUN_0036af00, its row named after it (D15) */
    virtual ~Object016a8b90();

  private:
    int tailLightType; /* +0x24 */
    int currentType;   /* +0x28: the type the fades below were started for (0x36ba79, 0x36bdbd) */
    /* two fades and a colour's, not registered: what the update
     * (FUN_0036ba10) goes from and to, the time it takes and the time spent
     * (`vaddss` of the frame's time, `vminss` with the span, 0x36bde7 to
     * 0x36bdf0; the ratio 0x36c099 to 0x36c0a1) */
    float intensityFrom;     /* +0x2c: the first light's (0x36bb38) */
    float intensityTo;       /* +0x30 */
    float intensitySpan;     /* +0x34 */
    float intensityTime;     /* +0x38 */
    float materialFrom;      /* +0x3c: the material's parameter (0x36bb9a) */
    float materialTo;        /* +0x40 */
    float materialSpan;      /* +0x44 */
    float materialTime;      /* +0x48 */
    Value0134a530 colorFrom; /* +0x4c: the first light's colour (0x36bbf2) */
    Value0134a530 colorTo;   /* +0x54: the tail light's (0x36bbe1) */
    float colorSpan;         /* +0x5c */
    float colorTime;         /* +0x60 */
    int colorActive;         /* +0x64: 1 while the colour's fade runs (0x36bbfd, 0x36bf70) */
    Ref00503fb0<Object016b9108> held68;      /* +0x68: registered "MaterialDefinition" */
    RefArray0134f620<Object016b87c8> lights; /* +0x70: registered "Light" */
    /* +0x88 to +0xa8: registered "CondorTailLight", each made by the
     * constructor */
    Ref00503fb0<Object016c7700> held88;
    Ref00503fb0<Object016c7700> held90;
    Ref00503fb0<Object016c7700> held98;
    Ref00503fb0<Object016c7700> helda0;
    Ref00503fb0<Object016c7700> helda8;
    int enableBlink;      /* +0xb0 */
    float blinkTime;      /* +0xb4: the time in the blink, taken back by its span (0x36bfba to
                                * 0x36bfdc); not registered */
    float blinkSpan;      /* +0xb8 */
    float blinkIntensity; /* +0xbc */
};

static_assert(sizeof(Object016a8b90) == 0xc0, "Object016a8b90: the registered 0xc0 bytes");

#endif
