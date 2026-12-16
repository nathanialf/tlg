/* src/include/tlg_game_object016bd8e8.h: the class whose vtable is at
 * 0x16bd8e8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD8E8_H
#define TLG_GAME_OBJECT016BD8E8_H

#include "tlg_game_jsdesc.h"
#include "tlg_game_member00e56c10.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16bd8e8
 * (config/vtables.derived.base.txt, stored by FUN_00e56c10), over
 * Object016b85e0: a shared object at +0x4d0 and sixteen names from +0x944.
 * Its complete destructor (0xe56e40; the deleting one 0xe56ef0) releases the
 * names last to first, drops the shared object, then runs the base's as a
 * tail call. The destructor is the class's key function, so
 * leaf_00e56e40.cpp emits the vtable. The other fields are not traced. */
class Object016bd8e8 : public Object016b85e0 /* derived name */
{
  public:
    Object016bd8e8(const Name &name);
    virtual ~Object016bd8e8();

  private:
    int unknown238;                         /* +0x238: 16 from the constructor */
    int unknown23c;                         /* +0x23c: 1 from the constructor */
    u8 unknown240[0x70];                    /* +0x240: zero from the constructor */
    Vec4 unknown2b0;                        /* +0x2b0: zero again once the buffer is made */
    u8 unknown2c0[0x210];                   /* +0x2c0: zero from the constructor */
    SharedRef00901550<JsUnknown> shared4d0; /* +0x4d0: a buffer of 0x290 bytes */
    Member00e56c10 unknown4d8; /* +0x4d8: not stored by the constructor or the destructor */
    Vec4 unknown4e0;           /* +0x4e0: (32, 3, 0.2, 1) */
    float unknown4f0;          /* +0x4f0: 128 */
    float unknown4f4;          /* +0x4f4: 128 */
    float unknown4f8;          /* +0x4f8 */
    float unknown4fc;          /* +0x4fc */
    float unknown500[4];       /* +0x500: 32, 3, 0.2, 1 */
    float unknown510;          /* +0x510: 2 */
    float unknown514;          /* +0x514 */
    float unknown518;          /* +0x518 */
    float unknown51c;          /* +0x51c */
    float unknown520;          /* +0x520: 128 */
    float unknown524;          /* +0x524: 128 */
    float unknown528;          /* +0x528 */
    float unknown52c;          /* +0x52c */
    float unknown530;          /* +0x530: 4 */
    float unknown534;          /* +0x534: 1 */
    float unknown538[4];       /* +0x538 */
    u64 unknown548;            /* +0x548 */
    Vec4 unknown550[16];       /* +0x550: (0, 0, 0, 1) each */
    Vec4 unknown650[16];       /* +0x650: (0, 0, 0, 1) each */
    Vec4 unknown750[16];       /* +0x750: (32, 3, 0.2, 1) each */
    float unknown850[16];      /* +0x850 */
    float unknown890[16];      /* +0x890 */
    u32 unknown8d0;            /* +0x8d0: 0xff377878, a colour */
    float unknown8d4;          /* +0x8d4: 1.4 */
    float unknown8d8;          /* +0x8d8: 0.01 */
    float unknown8dc;          /* +0x8dc: 1 */
    float unknown8e0[16];      /* +0x8e0: 1e9 each */
    int unknown920;            /* +0x920 */
    float unknown924;          /* +0x924: 0.5 */
    float unknown928;          /* +0x928: 3 */
    float unknown92c;          /* +0x92c: 0.95 */
    int unknown930;            /* +0x930: -1 */
    float unknown934;          /* +0x934: 0.002 */
    u64 unknown938;            /* +0x938 */
    int unknown940;            /* +0x940: 1 */
    Name names944[16];         /* +0x944 */
};

#endif
