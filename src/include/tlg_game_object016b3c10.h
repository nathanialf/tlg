/* src/include/tlg_game_object016b3c10.h: the class whose vtable is at
 * 0x16b3c10 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3C10_H
#define TLG_GAME_OBJECT016B3C10_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: a record of 0x30 bytes the class below holds at +0x1a0 and
 * +0x1d0, made by its constructor before the body: a point (0, 0, 0, 1)
 * stored unaligned, a 16-byte-aligned point and two floats (FUN_00ae5ad0:
 * (0, 0.57, 0.05, 1), 0.37, 0.2 and (0, 0.55, 0.13, 1), 0.6, 0.4) */
struct Record016b3c10 { /* derived name */

    Record016b3c10(float y, float z, float first, float second)
        : unknown0(0.0f, 0.0f, 0.0f, 1.0f), unknown10(0.0f, y, z, 1.0f), unknown20(first),
          unknown24(second)
    {
    }

    Float4 unknown0;   /* +0x0 */
    Float4A unknown10; /* +0x10 */
    float unknown20;   /* +0x20 */
    float unknown24;   /* +0x24 */
    u8 unknown28[0x8];
};

/* derived names: the class whose vtable is at 0x16b3c10
 * (config/vtables.derived.base.txt, stored by FUN_00ae5ad0 FUN_00ae5de0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields
 * from +0x24 are traced only where its destructor FUN_00ae5de0 tears them down
 * (the Names at +0x208, +0x16c, +0x154, +0x150, +0x8c, +0x24); the rest are not traced. */
class Object016b3c10 : public Object016b9108 /* derived name */
{
  public:
    Object016b3c10(const Name &name); /* FUN_00ae5ad0 */
    virtual ~Object016b3c10();

  private:
    /* +0x24: released by the destructor (`mov eax, [rbx+0x24]; shl 5`);
     * "DEFAULT" from the constructor */
    Name name24;
    /* +0x28 to +0x20c: set by the constructor (FUN_00ae5ad0), not traced
     * further; the types from its stores (floats where it stores a float's
     * bits, ints where it stores 1, 2 or 10) */
    float unknown28;
    float unknown2c;
    Float4A unknown30;
    float unknown40;
    float unknown44;
    float unknown48;
    float unknown4c[4];
    float unknown5c;
    float unknown60;
    float unknown64;
    float unknown68;
    float unknown6c;
    float unknown70;
    float unknown74;
    float unknown78;
    float unknown7c[4];
    Name name8c; /* +0x8c: released by the destructor (`mov eax, [rbx+0x8c]; shl 5`) */
    float unknown90[4];
    float unknowna0;
    float unknowna4;
    float unknowna8;
    int unknownac;
    float unknownb0;
    float unknownb4;
    float unknownb8;
    float unknownbc;
    float unknownc0;
    float unknownc4;
    float unknownc8;
    float unknowncc;
    float unknownd0;
    u8 unknownd4[0xc];
    Float4A unknowne0;
    Float4A unknownf0;
    float unknown100;
    float unknown104;
    float unknown108;
    u8 unknown10c[0x4];
    float unknown110[3];
    float unknown11c;
    float unknown120;
    float unknown124;
    int unknown128;
    int unknown12c;
    int unknown130;
    int unknown134;
    int unknown138;
    int unknown13c;
    float unknown140;
    float unknown144;
    int unknown148;
    int unknown14c;
    Name name150; /* +0x150: released by the destructor (`mov eax, [rbx+0x150]; shl 5`) */
    Name name154; /* +0x154: released by the destructor (`mov eax, [rbx+0x154]; shl 5`) */
    float unknown158[4];
    int unknown168;
    Name name16c; /* +0x16c: released by the destructor (`mov eax, [rbx+0x16c]; shl 5`) */
    int unknown170;
    int unknown174[3];
    float unknown180;
    float unknown184;
    float unknown188;
    float unknown18c;
    int unknown190;
    u8 unknown194[0xc];
    Record016b3c10 record1a0; /* +0x1a0 */
    Record016b3c10 record1d0; /* +0x1d0 */
    float unknown200;
    int unknown204;
    Name name208; /* +0x208: released by the destructor (`mov eax, [rbx+0x208]; shl 5`) */
    int unknown20c;
};

#endif
