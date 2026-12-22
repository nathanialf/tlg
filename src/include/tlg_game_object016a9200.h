/* src/include/tlg_game_object016a9200.h: the class whose vtable is at
 * 0x16a9200 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9200_H
#define TLG_GAME_OBJECT016A9200_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* the zero vector of float4_points.cpp (derived name): +0x30 is built from it */
extern const Float4Data FLOAT4_ZERO;

/* derived names: the class whose vtable is at 0x16a9200
 * (config/vtables.derived.base.txt, stored by its creator FUN_003e7730, where
 * its constructor is inlined after Object016b9108's), derived from Object016b9108. 0xb0 bytes
 * (`mov edi, 0xb0` before operator new in the creator). Its fields are traced only where the creator sets them. The destructor is the class's key function (leaf_003e78d0.cpp). */
class Object016a9200 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, zero from
     * +0x30 to +0x44 and from +0x50 to +0x60, 1.0 at +0x60 and +0x64, zero
     * at +0x68 and +0x70, and the 48 bytes from +0x80 cleared */
    Object016a9200(const Name &name)
        : Object016b9108(name), offsetTrs(FLOAT4_ZERO), unknown40(0),
          offsetRot(0.0f, 0.0f, 0.0f, 0.0f), radius(1.0f), height(1.0f)
    {
        handles[0] = 0;
        handles[1] = 0;
        handles[2] = 0;
        for (int i = 0; i < 6; ++i)
            unknown80[i] = 0;
    }

    virtual ~Object016a9200();

    /* derived names: the offset and its angles, each handed back whole; out
     * of line beside the destructor (leaf_003e78d0.cpp), put in line by the
     * link: at their three uses the angles are one 16-byte load of integer
     * lanes taken apart (0x3e83a9, 0x3eb2fe, 0x3eb89d), where a field read in
     * the caller's own unit is three float loads */
    Float4 translation() const; /* derived name */
    Float4 rotation() const;    /* derived name */

  private:
    u8 unknown24[0xc];
    Float4 offsetTrs; /* +0x30: "offsetTrs": from the extension's position, in its rotation */
    int unknown40;    /* +0x40: registered "offsetDist"; 0 from the constructor */
    u8 unknown44[0xc];
    Float4 offsetRot; /* +0x50: "offsetRot": three angles */

  public:
    /* +0x60: "radius" (the registration's name: the class is registered as
     * "Ai2Obstacle", FUN_003e8650 at 0x3e92db); 1.0 from the constructor; a
     * script sets it (FUN_003e7330) */
    float radius;
    float height; /* +0x64: "height"; 1.0 from the constructor */
    /* +0x68: its obstacle's handle in each of the three navmeshes' pools
     * (FUN_003e8300 stores what FUN_00908fb0 returns, 0x3e846c) */
    u32 handles[3];

  private:
    u8 unknown74[0xc];
    void *unknown80[6]; /* +0x80: null from the constructor; not traced */
};

#endif
