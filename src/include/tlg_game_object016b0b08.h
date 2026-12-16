/* src/include/tlg_game_object016b0b08.h: the class whose vtable is at
 * 0x16b0b08 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B0B08_H
#define TLG_GAME_OBJECT016B0B08_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8d40.h"
#include "tlg_game_record01374420.h"
#include "tlg_game_shared.h"

/* derived names: the class whose vtable is at 0x16b0b08
 * (config/vtables.derived.base.txt, stored by its creator FUN_009012d0 and its
 * destructor FUN_00903940), derived from Object016b8d40. 0x260 bytes (`mov
 * edi, 0x260` before operator new in the creator). Its fields are traced
 * where the destructor tears them down. The destructor is the class's key
 * function (leaf_00903940.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016b0b08 : public Object016b8d40 /* derived name */
{
  public:
    /* "WetModifier" (regs FUN_008f61f0 0x8ff4ef: 0x260 bytes, parent Modifier; its fields
     * from +0x1b8); inlined in the creator (0x9013dd to 0x90150f): the members cleared and
     * the two boxes made empty, then the registered defaults set in the body, +0x54 last
     * (the stores in that order: +0x250 before +0x1b8) */
    Object016b0b08(const Name &name)
        : Object016b8d40(name), unknown60(), unknown130(), unknown250(0)
    {
        flags = 0;
        fadeLength = 0.01f;
        fadeLerp = 0.5f;
        fadeOffset = 0.0f;
        drySpeed[0] = 0.1f;
        drySpeed[1] = 0.001f;
        watchMotion = 0;
        unknown1d4 = 0;
        unknown200 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        paintColor = 0xffe6fab4;
        unknown258 = 1.0f;
        unknown54 = 0;
    }

    virtual ~Object016b0b08();

    /* the sum of the records' ints at +0x18, each shifted left by 16, under
     * the array's lock (called by FUN_00532bf0 and FUN_005330f0) */
    int FUN_00904990();

  private:
    /* derived name: a box made empty (the least corner at +1e9, the greatest at -1e9, both
     * w 1: one 32-byte constant, 0x14e4e60, stored at +0x210 and +0x230) */
    struct Box {
        Box()
            : least(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f),
              greatest(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f)
        {
        }

        Float4A least;    /* +0x0 */
        Float4A greatest; /* +0x10 */
    };

    u32 unknown54;                          /* +0x54: cleared last in the constructor */
    u8 unknown58[0x8];                      /* +0x58: not stored by the creator */
    u8 unknown60[0xc0];                     /* +0x60: zero from the creator */
    SharedRef00901550<JsUnknown> shared120; /* +0x120: zero from the creator */
    u8 unknown128[0x8];                     /* +0x128: not stored by the creator */
    u8 unknown130[0x60];                    /* +0x130: zero from the creator */
    SharedRef00901550<JsUnknown> shared190; /* +0x190: zero from the creator */
    u8 unknown198[0x8];
    Array01343a80<Record01374420> records1a0; /* +0x1a0 */
    u32 flags;                                /* +0x1b8 (kind 1) */
    float fadeLength;                         /* +0x1bc */
    float fadeLerp;                           /* +0x1c0 */
    float fadeOffset;                         /* +0x1c4 */
    float drySpeed[2];                        /* +0x1c8 (kind 5) */
    int watchMotion;                          /* +0x1d0 */
    int unknown1d4;                           /* +0x1d4 */
    Ref00503fb0<Object016b9108> held1d8;      /* +0x1d8 */
    Ref00503fb0<Object016b9108> held1e0;      /* +0x1e0 */
    Ref00503fb0<Object016b9108> held1e8;      /* +0x1e8 */
    Ref00503fb0<Object016b9108> held1f0;      /* +0x1f0 */
    Float4A unknown200;                       /* +0x200: zero from the creator */
    Box boxes[2];                             /* +0x210 */
    int unknown250;                           /* +0x250 */
    u32 paintColor;                           /* +0x254 (kind 9) */
    float unknown258;                         /* +0x258: 1 from the creator */
};

#endif
