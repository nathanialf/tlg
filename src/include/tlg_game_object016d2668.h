/* src/include/tlg_game_object016d2668.h: the class whose vtable is at
 * 0x16d2668 (game region; docs/TARGETS.md). The field names are the
 * registration's (WindBreeze); the others are derived. */
#ifndef TLG_GAME_OBJECT016D2668_H
#define TLG_GAME_OBJECT016D2668_H

#include "tlg_types.h"
#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_math.h"

/* derived name: the type of Object016d2668 (WindBreeze; `mov rsi,
 * [0x598a048]` before the making in slots 8 and 13 of the vtable at
 * 0x16baba8) */
extern Type00503fb0 *D_598a048;

/* derived names: the class whose vtable is at 0x16d2668
 * (config/vtables.derived.base.txt, stored by FUN_00d76e10): WindBreeze
 * (regs FUN_00d76fb0 0xd77e15: 0x70 bytes). Its slots 2 to 4 are the
 * base's; its destructor is the shared inline pair
 * (tlg_game_object016b9108_inline.h). The object slots 8 and 13 of the
 * vtable at 0x16baba8 make (tlg_game_value00d7ee10.h) is one of these. */
class Object016d2668 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d76e10 (0xd76f1d to 0xd76f6e): the two
     * scales from one 16-byte constant (1, 2, 1, 0.7), the speeds 3 and 4,
     * the rest zero but the direction's z, 1 */
    Object016d2668(const Name &name)
        : Object016b9108(name), cycleScale(1.0f, 2.0f), waveScale(1.0f, 0.7f),
          waveSpeed(3.0f, 4.0f), waveOffsets(0.0f, 0.0f), waveScroll(0.0f, 0.0f),
          windDir(0.0f, 0.0f, 1.0f, 0.0f), intensity(0.0f), turbulence(0.0f)
    {
    }

    virtual ~Object016d2668() {}

    /* the making by the registry, as its own inline function: the name's
     * temporary ends inside it, so its release is gone once the call is
     * known not to change it (as Value00d48670's, tlg_game_object016ba510.h) */
    static Object016d2668 *make()
    {
        return static_cast<Object016d2668 *>(FUN_00cbc5a0(D_5945a38, D_598a048, Name(), 0));
    }

  private:
    Float2 cycleScale;  /* +0x24 */
    Float2 waveScale;   /* +0x2c */
    Float2 waveSpeed;   /* +0x34 */
    Float2 waveOffsets; /* +0x3c */
    Float2 waveScroll;  /* +0x44 */
    u8 unknown4c[0x4];  /* not traced */
    Float4 windDir;     /* +0x50 */
    float intensity;    /* +0x60 */
    float turbulence;   /* +0x64 */
    u8 unknown68[0x8];  /* not traced */
};

#endif
