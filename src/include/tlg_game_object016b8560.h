/* src/include/tlg_game_object016b8560.h: the class whose vtable is at
 * 0x16b8560 (game region; docs/TARGETS.md), moved out of
 * leaf_00c32020.cpp. Every name here is derived but the field names the
 * type registers. */
#ifndef TLG_GAME_OBJECT016B8560_H
#define TLG_GAME_OBJECT016B8560_H

#include "tlg_game_float2.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016b9108.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5938c38]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_5938c38;

/* derived names: the class whose vtable is at 0x16b8560
 * (config/vtables.derived.base.txt, stored by FUN_00c2efa0 FUN_00c32020),
 * derived from Object016b9108: the type registered as
 * "ElectricityEffectSettings" (0x5938c38, 0x130 bytes; regs.txt), its
 * registered fields at their offsets and kinds (4 a float, 5 two, 7 four, 9
 * a colour, 10 a name, 12 a reference). The four-float fields are stored
 * aligned (`vmovaps` at +0x80, +0xb0, +0x110). The destructor FUN_00c32020
 * releases the reference and the name. */
class Object016b8560 : public Object016b9108 /* derived name */
{
  public:
    /* the settings of a name, made unless there are any (FUN_00cbc5a0), the
     * type read once the name is there (0xc33a89) */
    static Object016b8560 *find(Object05945a38 *owner, const Name &name) /* derived name */
    {
        return static_cast<Object016b8560 *>(FUN_00cbc5a0(owner, D_5938c38, name, 0));
    }

    /* inlined in the creator FUN_00c2efa0 (0xc2f0ad to 0xc2f1d0): every field
     * assigned in the body, in the order of the base's stores; the colour
     * first (its four bytes and intensity in one constant with lineWidth,
     * 0x1543a10), wave and spiral last (0x14e8020) */
    Object016b8560(const Name &name) : Object016b9108(name)
    {
        color = Color00c8abb0(0x45, 0x67, 0xa0, 0xff, 32.0f);
        lineWidth = Float2Data{0.015f, 0.03f};
        noiseLifeTimeMinMax = Float2Data{0.1f, 0.2f};
        waveLifeTimeMinMax = Float2Data{0.5f, 1.0f};
        spiralLifeTimeMinMax = Float2Data{0.3f, 0.6f};
        targetLifeTimeMinMax = Float2Data{0.25f, 0.7f};
        branchLifeTimeMinMax = Float2Data{0.0f, 0.4f};
        branchSuspendTimeMinMax = Float2Data{0.3f, 0.5f};
        unknown60 = 1;
        noiseWidth = Float2Data{0.08f, 0.3f};
        division = 48.0f;
        slideSpeed = Float2Data{3.5f, 4.5f};
        branchPointRange = Float4A(0.5f, 1.0f, 1.0f, 0.0f);
        slideDist = Float4A(0.5f, 0.5f, 1.0f, 0.0f);
        branchTargetRange = Float2Data{2.0f, 5.0f};
        branchOpacity = 0.05f;
        bloomIntensityOffset = 0.0f;
        baseLightIntensity = 4.0f;
        attenuation = Float4A(1000.0f, 2.0f, 0.0f, 0.0f);
        lightLifeTimeMinMax = Float2Data{0.1f, 0.4f};
        lightColor = Color00c8abb0(0xff, 0xff, 0xff, 0xff, 1.0f);
        lightInterval = 5.0f;
        lightAttenRadius = 10.0f;
        targetRange = Float2Data{4.0f, 6.0f};
        chanceToMiss = 0.0f;
        wave = Float4A(0.1f, 1.0f, 0.0f, 1.0f);
        spiral = Float4A(1.0f, 0.025f, 30.0f, 1.0f);
    }

    /* leaf_00c32020.cpp, the key function: that file emits the vtable */
    virtual ~Object016b8560();

  private:
    Name locatorName;               /* +0x24: "locatorName" */
    Float2 noiseLifeTimeMinMax;     /* +0x28: "noiseLifeTimeMinMax" */
    Float2 waveLifeTimeMinMax;      /* +0x30: "waveLifeTimeMinMax" */
    Float2 spiralLifeTimeMinMax;    /* +0x38: "spiralLifeTimeMinMax" */
    Float2 targetLifeTimeMinMax;    /* +0x40: "targetLifeTimeMinMax" */
    Float2 branchLifeTimeMinMax;    /* +0x48: "branchLifeTimeMinMax" */
    Float2 branchSuspendTimeMinMax; /* +0x50: "branchSuspendTimeMinMax" */
    Float2 noiseWidth;              /* +0x58: "noiseWidth" */
    int unknown60;                  /* +0x60 */
    Color00c8abb0 color;            /* +0x64: "color" */
    Float2 lineWidth;               /* +0x6c: "lineWidth" */
    Float2 slideSpeed;              /* +0x74: "slideSpeed" */
    u8 unknown7c[0x4];              /* +0x7c: not stored by the constructor */
    Float4A slideDist;              /* +0x80: "slideDist" */
    float division;                 /* +0x90: "division" */
    Float2 targetRange;             /* +0x94: "targetRange" */
    Float2 branchTargetRange;       /* +0x9c: "branchTargetRange" */
    float chanceToMiss;             /* +0xa4: "chanceToMiss" */
    u8 unknownA8[0x8];              /* +0xa8: not stored by the constructor */
    Float4A branchPointRange;       /* +0xb0: "branchPointRange" */
    float branchOpacity;            /* +0xc0: "branchOpacity" */
    float baseLightIntensity;       /* +0xc4: "baseLightIntensity" */
    Float2 lightLifeTimeMinMax;     /* +0xc8: "lightLifeTimeMinMax" */
    Color00c8abb0 lightColor;       /* +0xd0: "lightColor" */
    float lightInterval;            /* +0xd8: "lightInterval" */
    float lightAttenRadius;         /* +0xdc: "lightAttenRadius" */
    float bloomIntensityOffset;     /* +0xe0: "bloomIntensityOffset" */
    u8 unknownE4[0xc];              /* +0xe4: not stored by the constructor */
    Float4A wave;                   /* +0xf0: "wave" */
    Float4A spiral;                 /* +0x100: "spiral" */
    Float4A attenuation;            /* +0x110: "attenuation" */
    /* +0x120: "Texture", a counted reference, released by the destructor
     * (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the count
     * dropped) */
    Ref00503fb0<Object016b9108> texture;
};

#endif
