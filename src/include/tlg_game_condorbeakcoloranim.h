/* src/include/tlg_game_condorbeakcoloranim.h: the registered
 * "CondorBeakColorAnim" (0xb0 bytes, FUN_002370b0 at 0x25dfce; game region,
 * docs/TARGETS.md), which the condor holds at +0x758 as "beakAnim". The
 * names of its registered fields are the registration's. */
#ifndef TLG_GAME_CONDORBEAKCOLORANIM_H
#define TLG_GAME_CONDORBEAKCOLORANIM_H

#include "tlg_game_color0134a530.h"
#include "tlg_game_float2.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b9108.h"

class CondorBeakColorAnim : public Object016b9108
{
  public:
    /* derived name: both colours put back to their defaults, on the two
     * materials too. In line in FUN_00301810 (0x3018d2 to 0x301927), its one
     * site (inferred to be a member as the condor's other parts' resets
     * are) */
    void reset()
    {
        shownBaseColor = baseDefaultColor;
        baseAnimColor = baseDefaultColor;
        shownLayerColor = layerDefaultColor;
        layerAnimColor = layerDefaultColor;
        unknown54 = 0.0f;
        unknown60 = 0.0f;
        unknown64 = 0.0f;
        insureLerpTime = Float2(0.1f, 0.0f);
        if (baseMaterial.get())
            baseMaterial.get()->color = baseDefaultColor;
        if (layerMaterial.get())
            layerMaterial.get()->color = layerDefaultColor;
    }

  private:
    Value0134a530 baseAnimColor;     /* +0x24 */
    Value0134a530 baseDefaultColor;  /* +0x2c */
    Value0134a530 layerAnimColor;    /* +0x34 */
    Value0134a530 layerDefaultColor; /* +0x3c */
    Value0134a530 shownBaseColor;    /* +0x44: derived name, not registered */
    Value0134a530 shownLayerColor;   /* +0x4c: derived name, not registered */
    float unknown54;                 /* +0x54: 0 from reset(); not traced */
    Float2 insureLerpTime;           /* +0x58: set whole (`mov qword`, 0x3018ff) */
    float unknown60;                 /* +0x60: 0 from reset(); not traced */
    float unknown64;                 /* +0x64: the same */
    float delayValueLevel;           /* +0x68 */
    int animValueType;               /* +0x6c */
    float forceSourceValue;          /* +0x70 */
    u8 unknown74[0x4];
    Ref00503fb0<Object016b8b70> baseMaterial;  /* +0x78: a "MaterialDefinition" */
    Ref00503fb0<Object016b8b70> layerMaterial; /* +0x80: the same */
    u8 unknown88[0xb0 - 0x88];
};

static_assert(sizeof(CondorBeakColorAnim) == 0xb0, "CondorBeakColorAnim: the registered size");

#endif
