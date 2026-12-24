/* src/include/tlg_game_object016ae020.h: the group of the red-hot pulses,
 * for its creator and destructors (leaf_007d9450.cpp) and its frame
 * (leaf_007d9f00.cpp). */
#ifndef TLG_GAME_OBJECT016AE020_H
#define TLG_GAME_OBJECT016AE020_H

#include "tlg_types.h"
#include "tlg_game_decalpulseredhot.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c29c00.h"

/* derived name: the cooled colour's default, copied whole (an 8-byte copy:
 * one 64-bit immediate, `movabs rax, 0x3f80000000000000` at 0x7d93a0, stored
 * at +0x2bc); no copy of its own in the executable */
static const Color00c8abb0 coolColorDefault(0x00, 0x00, 0x00, 0x00, 1.0f);

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16ae020 (config/vtables.derived.base.txt; its constructor FUN_007d9220):
 * it stores the vtable, releases its counted reference at +0x278, then its
 * base Object00c29c00's destructor (leaf_00c29c00.cpp), inlined in the
 * module. FUN_007d9520, slot 1, is the deleting one. The other members are
 * not traced. */
class Object016ae020 : public Object00c29c00 /* derived name */
{
  public:
    /* inlined in the creator FUN_007d9220: DecalGroup's constructor (a call
     * at the unit stage, so this one's store chunk starts at its vptr), the
     * vptr, then the members in order (radius to coolingAlphaTime one 32-byte
     * vector store of the constant 0x14e4ce0; hotColor byte by byte) */
    Object016ae020(const Name &name)
        : Object00c29c00(name), flags(2), MaterialDefinition(), unknown280(0), unknown288(0),
          unknown28c(1.0f), unknown290(-1), radius(1.0f), thickness(0.8f), occupancy(0.1f),
          heatRadius(0.8f), heatingColorTime(0.5f), heatingAlphaTime(0.1f), coolingColorTime(15.0f),
          coolingAlphaTime(10.0f), hotColor(0xf3, 0x09, 0x00, 0xff, 2.0f),
          coolColor(coolColorDefault), emissive(8.0f)
    {
    }

    virtual ~Object016ae020();

    /* slot 10 (FUN_007d9f00) */
    virtual void update(float time);

  private:
    /* registered as "DecalPulseRedhotGroup" (type record 0x58193a0, 0x2d0
     * bytes, parent "DecalGroup", the field names below: regs.txt) */
    u32 flags; /* +0x270 */
    /* +0x278: a counted reference, released by the destructor before the
     * base's */
    Ref00503fb0<Object016b9108> MaterialDefinition;
    void *unknown280; /* +0x280: zero from the creator */
    int unknown288;   /* +0x288: zero from the creator */
    float unknown28c; /* +0x28c: 1.0 from the creator */
    /* +0x290: -1 from the creator and when the decals are emptied; a
     * spent redhot at this index sets it back to -1, and only one past it
     * is removed (FUN_007d9f00) */
    int unknown290;
    float radius;            /* +0x294 */
    float thickness;         /* +0x298 */
    float occupancy;         /* +0x29c */
    float heatRadius;        /* +0x2a0 */
    float heatingColorTime;  /* +0x2a4 */
    float heatingAlphaTime;  /* +0x2a8 */
    float coolingColorTime;  /* +0x2ac */
    float coolingAlphaTime;  /* +0x2b0 */
    Color00c8abb0 hotColor;  /* +0x2b4 */
    Color00c8abb0 coolColor; /* +0x2bc */
    float emissive;          /* +0x2c4 */
    u8 unknown2c8[0x8];      /* the rest of the 0x2d0 bytes; not traced */
};

#endif
