/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108.h"
#include "tlg_lua_bindings.h"

/* derived names: the class whose vtable is at 0x16b4bd0
 * (config/vtables.derived.base.txt, stored by FUN_00b0e100), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its type registers as
 * "EnvParameter" (FUN_0084cdc0 at 0x84f9c1: 0xc0 bytes, the root as its
 * parent); the field names, offsets and kinds below are the registration's
 * (kind 4 a float, 7 a four-float value, 9 a colour and its intensity, 1 a
 * named value). */
class Object016b4bd0 : public Object016b9108 /* derived name */
{
  public:
    /* every field cleared, then the colours made white at full intensity
     * and the white level 1 (FUN_00b0e100 inlines it: the zeros as runs
     * broken at the padding, 0xb0e22a..0xb0e259, then the defaults over
     * them, 0xb0e264..0xb0e280) */
    Object016b4bd0(const Name &name)
        : Object016b9108(name), bloomThreshold(0.0f), bloomAmount(0.0f),
          ssao(0.0f, 0.0f, 0.0f, 0.0f), blackLevel(0.0f), whiteLevel(0.0f), cameraBlurScale(0.0f),
          waterFogParam(0.0f, 0.0f, 0.0f, 0.0f), waterHeightFogMax(0.0f),
          fogParam(0.0f, 0.0f, 0.0f, 0.0f), fogParam2(0.0f, 0.0f, 0.0f, 0.0f),
          fogNearColor(0, 0, 0, 0, 0.0f), fogFarColor(0, 0, 0, 0, 0.0f),
          heightFogColor(0, 0, 0, 0, 0.0f), heightFogTop(0.0f), heightFogBottom(0.0f),
          heightFogMax(0.0f), InterpolateFlag(0)
    {
        fogNearColor = Color00c8abb0(255, 255, 255, 255, 1.0f);
        fogFarColor = Color00c8abb0(255, 255, 255, 255, 1.0f);
        heightFogColor = Color00c8abb0(255, 255, 255, 255, 1.0f);
        whiteLevel = 1.0f;
    }

    virtual ~Object016b4bd0();

    float bloomThreshold;         /* +0x24 */
    float bloomAmount;            /* +0x28 */
    Float4A ssao;                 /* +0x30 */
    float blackLevel;             /* +0x40 */
    float whiteLevel;             /* +0x44 */
    float cameraBlurScale;        /* +0x48 */
    Float4A waterFogParam;        /* +0x50 */
    float waterHeightFogMax;      /* +0x60 */
    Float4A fogParam;             /* +0x70 */
    Float4A fogParam2;            /* +0x80 */
    Color00c8abb0 fogNearColor;   /* +0x90 */
    Color00c8abb0 fogFarColor;    /* +0x98 */
    Color00c8abb0 heightFogColor; /* +0xa0 */
    float heightFogTop;           /* +0xa8 */
    float heightFogBottom;        /* +0xac */
    float heightFogMax;           /* +0xb0 */
    int InterpolateFlag;          /* +0xb4: on the table of "interpolateFlag" */
};

/* derived name: the complete destructor: the body is empty and the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00b0e340,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016b4bd0::~Object016b4bd0() {}

/* derived name: the type of Object016b4bd0 (EnvParameter) */
extern Type00503fb0 *D_5831930;

/* derived name: the creator of Object016b4bd0 (EnvParameter), of
 * FUN_002188b0's signature (the first argument is not used): the object's
 * 0xc0 bytes are allocated, the creation lock taken, the type left for
 * Object016b9108's constructor (`mov [0x59458a8], rax` at 0xb0e201) and the
 * object constructed in place. FUN_0084cdc0 passes its address to the type
 * registry (lea at 0x84f9a5). */
Object016b9108 *FUN_00b0e100(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b4bd0));
    D_59458a4.lock();
    D_59458a8 = D_5831930;
    return new (memory) Object016b4bd0(name);
}
