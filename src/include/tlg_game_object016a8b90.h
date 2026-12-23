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
#include "tlg_game_object00c9c8d0.h"
#include "tlg_game_object016b87c8.h"
#include "tlg_game_object016b9108_inline.h"

/* derived names: a value on its way to another: the time it takes and the
 * time spent, which the update adds the frame's to and holds at the span
 * (`vaddss`, `vminss`, 0x36bde7 to 0x36bdf0; the ratio 0x36c099 to 0x36c0a1).
 * The light has three in a row, two of a float and one of a colour. A member
 * of its own and not four fields of the light: the zeros of the colour's span
 * and time are two stores at the end of a run (0x301958, 0x30195f), and so
 * are its time's and the light's own +0x64 in the update (0x36bbf6,
 * 0x36bbfd), where fields of one record are one 8-byte store. */
template <class T> struct Fade016a8b90 { /* derived name */
    T from;
    T to;
    float span;
    float time;
};

/* derived names: the class whose vtable is at 0x16a8b90
 * (config/vtables.derived.base.txt, stored by FUN_0036af00 FUN_0036b650), derived from
 * Object016b9108: its slots 2 to 4 are the base's.
 * The creator FUN_0036ada0 allocates 0xc0 bytes (`mov edi, 0xc0` before operator new). */
class Object016a8b90 : public Object016b9108 /* derived name */
{
  public:
    Object016a8b90(const Name &name); /* FUN_0036af00, its row named after it (D15) */
    virtual ~Object016a8b90();

    /* derived name: the fades put back, the lights turned off, the material's
     * first vector's y made 1. In line in FUN_00301810 (0x301935 to
     * 0x3019e7), its one site (inferred to be a member as the condor's other
     * parts' resets are) */
    void reset()
    {
        tailLightType = 0;
        currentType = 0;
        intensity.from = 0.0f;
        intensity.to = 0.0f;
        intensity.span = 0.0f;
        intensity.time = 0.0f;
        material.from = 0.0f;
        material.to = 0.0f;
        material.span = 0.0f;
        material.time = 0.0f;
        color.from.color = 0;
        color.from.scale = 1.0f;
        color.to.color = 0;
        color.to.scale = 1.0f;
        color.span = 0.0f;
        color.time = 0.0f;
        for (unsigned i = 0; i < lights.size(); ++i) {
            lights.at(i)->color.scale = 0.0f;
            lights.at(i)->lightFlags |= 1;
        }
        Object016b8b70 *definition = held68.get();
        if (definition && definition->customParamArray.size() != 0) {
            /* read as four floats, each a 4-byte load (0x3019b9 to 0x3019c4), as
             * the update (0x36c247 to 0x36c25e) and FUN_00b1fa70 (`vmovups`,
             * 0xb1fb8a) read it */
            Float4A value(definition->customParamArray.at(0).unaligned());
            value.y = 1.0f;
            FUN_00c9c8d0(definition, 0, value);
        }
        colorActive = 0;
        enableBlink = 0;
        blinkTime = 0.0f;
    }

    /* +0x24: FUN_002359b0 makes it 2, FUN_00230ed0 0 */
    int tailLightType;

  private:
    int currentType; /* +0x28: the type the fades below were started for (0x36ba79, 0x36bdbd) */
    /* not registered: what the update (FUN_0036ba10) goes from and to */
    Fade016a8b90<float> intensity; /* +0x2c: the first light's (0x36bb38) */
    Fade016a8b90<float> material;  /* +0x3c: the material's parameter (0x36bb9a) */
    Fade016a8b90<Value0134a530>
        color;       /* +0x4c: the first light's colour (0x36bbf2) to the tail light's (0x36bbe1) */
    int colorActive; /* +0x64: 1 while the colour's fade runs (0x36bbfd, 0x36bf70) */
    Ref00503fb0<Object016b8b70> held68;      /* +0x68: registered "MaterialDefinition" */
    RefArray0134f620<Object016b87c8> lights; /* +0x70: registered "Light" */
    /* +0x88 to +0xa8: registered "CondorTailLight", each made by the
     * constructor */
    Ref00503fb0<Object016c7700> held88;

  public:
    Ref00503fb0<Object016c7700> held90; /* the light FUN_002359b0 sets */

  private:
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
