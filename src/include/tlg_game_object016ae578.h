/* src/include/tlg_game_object016ae578.h: the class whose vtable is at
 * 0x16ae578 (game region; docs/TARGETS.md), moved out of
 * leaf_00812110.cpp. Every name here is derived but the field names the
 * type registers. */
#ifndef TLG_GAME_OBJECT016AE578_H
#define TLG_GAME_OBJECT016AE578_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_object01343880.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16ae578
 * (config/vtables.derived.base.txt, stored by FUN_00811ed0): slots 5, 6 and
 * 8 are Object01343880's (0x58a0, 0x1343880, 0x1af750), slot 7 its own
 * (FUN_00812210, leaf_00812110.cpp), and the link Base016d2068 at +0x38
 * (tlg_game_base016cbbf8.h; slot 7 puts the object in a list through it,
 * `lea rax, [rbx+0x38]` at 0x812335; the creator stores its 16 zero bytes
 * before the vptr store, 0x812002 then 0x812007, as a base's), as
 * Object00ced570 has it; +0x34 is not stored. The type FUN_001bd010 registers as
 * "DynamicLight" (0x581b0b0, 0xb0 bytes, parent EntityExt; regs.txt), its
 * registered fields at their offsets and kinds (1 an int, 4 a float, 5 two
 * floats, 7 four, 9 a colour); the fields from +0x38 to +0x6c are not
 * registered. */
class Object016ae578 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    /* inlined in the creator FUN_00811ed0 (0x81200a to 0x81205c): -1 at +0x48, +0x50 to +0x6c zero, the speed 60, the intensity's
     * range 1.6 and 0.2, the jitter 0.02 three times and 10, the colour's
     * bytes zero and its intensity 1, the colour's range zero */
    Object016ae578(const Name &name)
        : Object01343880(name), unknown48(-1.0f), unknown50(0.0f, 0.0f, 0.0f, 0.0f),
          unknown60(0.0f, 0.0f, 0.0f, 0.0f), flags(0), speed(60.0f), intensityRange{1.6f, 0.2f},
          jitterRnd(0.02f, 0.02f, 0.02f, 10.0f), colorBase(0x00, 0x00, 0x00, 0x00, 1.0f),
          colorRange(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    /* leaf_00812110.cpp, the key function: that file emits the vtable */
    virtual ~Object016ae578();

    /* slot 7: FUN_00812210 (leaf_00812110.cpp) */
    virtual void FUN_001af750();

  private:
    float unknown48;         /* +0x48 */
    u8 unknown4c[0x4];       /* +0x4c: not stored by the constructor */
    Float4 unknown50;        /* +0x50 */
    Float4 unknown60;        /* +0x60 */
    int flags;               /* +0x70: "flags" */
    float speed;             /* +0x74: "speed" */
    float intensityRange[2]; /* +0x78: "intensityRange" */
    Float4 jitterRnd;        /* +0x80: "jitterRnd" */
    Color00c8abb0 colorBase; /* +0x90: "colorBase" */
    u8 unknown98[0x8];       /* +0x98: not stored by the constructor */
    Float4 colorRange;       /* +0xa0: "colorRange" */
};

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x581b0b0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_581b0b0;

#endif
