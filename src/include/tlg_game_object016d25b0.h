/* src/include/tlg_game_object016d25b0.h: the class whose vtable is at
 * 0x16d25b0 and whose type registers as "WindSendExt" (game region;
 * docs/TARGETS.md). The field names in quotes below are the registration's
 * strings; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016D25B0_H
#define TLG_GAME_OBJECT016D25B0_H

#include <stddef.h>

#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d25b0
 * (config/vtables.derived.base.txt, stored by FUN_00d745a0 FUN_013bb900
 * FUN_013bba20), derived from Object01343880. 0xc0 bytes (`mov edi,
 * 0xc0` before operator new in the creator). It is the class of the type
 * D_598a010 points to: FUN_00d74760 registers it (FUN_00cbb0e0 at 0xd7634d:
 * the name "WindSendExt", the parent "EntityExt", the size 0xc0) with the
 * field records "Flags" at +0x40, "Pos" +0x50, "Vel" +0x60 and +0x70,
 * "Radius2" +0x74, "Force" +0x78, "Turbulence" +0x7c, "Blood" +0x80,
 * "Dirty" +0x84, "Water" +0x88, "BloodTime" +0x8c and "DirtyTime" +0x90. */
class Object016d25b0 : public Object01343880 /* derived name */
{
  public:
    /* the bits of "Flags", by the names of its table (FUN_00d74760: 0xd749c7
     * to 0xd74ff6, then "Flags" itself at 0xd75070) */
    enum {
        RadialSB = 1 << 0,
        DirectiveSB = 1 << 1,
        HideSB = 1 << 2,
        PushSB = 1 << 3,
        PaintSB = 1 << 4,
        BristleSB = 1 << 5,
        GroomSB = 1 << 6,
        TypeGrass = 1 << 7,
        TypeFur = 1 << 8,
        TypeCharacter = 1 << 9,
        TypeEffect = 1 << 10,
        Disabled = 1 << 11,
        SetAndClear = 1 << 12,
        ShowDebug = 1 << 13
    };

    /* inlined in the creator: the base built from the name, the vptr, `mov dword
     * [rbx+0x40], 0x101`, 32 bytes cleared at +0x50, 1.0, 0 and 1.0 from
     * +0x70, 16 bytes cleared at +0x7c, 1.0 twice from +0x8c, four floats at
     * +0xa0 from the constants at 0x1546840 (0, 0, 0, 1.0), `mov qword
     * [rbx+0xb8], 0` */
    Object016d25b0(const Name &name)
        : Object01343880(name), Flags(RadialSB | TypeFur), Pos(0.0f, 0.0f, 0.0f, 0.0f),
          Vel(0.0f, 0.0f, 0.0f, 0.0f), unknown70(1.0f), Radius2(0.0f), Force(1.0f),
          Turbulence(0.0f), Blood(0.0f), Dirty(0.0f), Water(0.0f), BloodTime(1.0f), DirtyTime(1.0f),
          unknowna0(0.0f), unknowna4(0.0f), unknowna8(0.0f), unknownac(1.0f)
    {
    }

    virtual ~Object016d25b0();

    u8 unknown34[0xc];
    int Flags; /* +0x40: 0x101 from the constructor */
    u8 unknown44[0xc];
    Float4A Pos;      /* +0x50 */
    Float4A Vel;      /* +0x60 */
    float unknown70;  /* +0x70: registered as "Vel" too */
    float Radius2;    /* +0x74 */
    float Force;      /* +0x78 */
    float Turbulence; /* +0x7c */
    float Blood;      /* +0x80 */
    float Dirty;      /* +0x84 */
    float Water;      /* +0x88 */
    float BloodTime;  /* +0x8c */
    float DirtyTime;  /* +0x90 */
    u8 unknown94[0xc];
    float unknowna0; /* +0xa0: 0.0 from the constructor; not traced */
    float unknowna4; /* +0xa4: 0.0 from the constructor; not traced */
    float unknowna8; /* +0xa8: 0.0 from the constructor; not traced */
    float unknownac; /* +0xac: 1.0 from the constructor; not traced */
    u8 unknownb0[0x8];
    /* +0xb8: a counted reference, empty from the constructor, released by
     * the destructor */
    Ref00503fb0<Object016b9108> heldb8;
};

static_assert(offsetof(Object016d25b0, Flags) == 0x40 && offsetof(Object016d25b0, Pos) == 0x50 &&
                  offsetof(Object016d25b0, DirtyTime) == 0x90 && sizeof(Object016d25b0) == 0xc0,
              "Object016d25b0");

/* derived name: the complete destructor FUN_013bb900: the body is empty; the
 * members are released, last first, then the base's destructor is inlined.
 * FUN_013bba20, slot 1, is the deleting one and holds this one inlined.
 * Defined here, so the unit that creates the object (leaf_00d745a0.cpp)
 * emits the vtable and both destructors. */
inline Object016d25b0::~Object016d25b0() {}

#endif
