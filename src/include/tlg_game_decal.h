/* src/include/tlg_game_decal.h: Decal, the class whose destructor is
 * 0xc298a0, a base of other game classes (game region; docs/TARGETS.md).
 * Its name and the field names marked registered are the executable's
 * registration of "Decal"; every other name here is derived. */
#ifndef TLG_GAME_DECAL_H
#define TLG_GAME_DECAL_H

#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_lua_bindings.h"

/* derived names: the type of the registered "color" of "Decal" (+0x80,
 * kind 7, regs FUN_00e10cd0 at 0xe27dc7): four floats in an array, 16-byte
 * aligned. The alignment is what the sizes show: "Decal" is registered at
 * 0xa0 bytes although its last field ends at +0x94, and the classes derived
 * from it keep their own fields from +0x94 ("DecalFootPrint" is registered
 * at 0xa0 too), so the class is 16-byte aligned and its tail padding reused.
 * The lanes are set one element at a time, which the stores merge into one
 * unaligned 16-byte store (`vmovups [r15+0x80]` at 0xc2984c, and at 0x7d90c4
 * and 0xb0c8f4 in the derived classes' creators). */
struct alignas(16) Color016b8450 {
    float rgba[4];

    Color016b8450(float r, float g, float b, float a)
    {
        rgba[0] = r;
        rgba[1] = g;
        rgba[2] = b;
        rgba[3] = a;
    }

    /* from a colour of bytes: red, green and blue each over 255 times the
     * intensity, alpha over 255 (FUN_00b0cd60: one scalar store a lane,
     * 0xb0d36a to 0xb0d394, the intensity's 1.0 folded) */
    Color016b8450(const Color00c8abb0 &colour)
    {
        rgba[0] = colour.r * colour.intensity / 255.0f;
        rgba[1] = colour.g * colour.intensity / 255.0f;
        rgba[2] = colour.b * colour.intensity / 255.0f;
        rgba[3] = colour.a / 255.0f;
    }
};

/* derived name: a value held between two bounds, by value: the low test on
 * the value, the high bound a minimum (`vminss`, then the low bound's select
 * after the byte's conversion at 0xb0d305 to 0xb0d339) */
inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: the value a weight of the way from one to another */
inline float lerp(float from, float to, float weight)
{
    return from + (to - from) * weight;
}

/* derived name: the colour a weight of the way from one to another, each
 * byte's lerp taken in floats (both bytes converted, then subtracted:
 * FUN_007d9f00 at 0x7da461 to 0x7da4d5), rounded and held to a byte's range,
 * returned by value (eight bytes in one register: FUN_00b0cd60's red and
 * alpha bytes taken by shifts from one 64-bit select whose other arm is the
 * black of intensity 1.0, 0x3f80000000000000 at 0xb0d32f) */
inline Color00c8abb0 lerp(const Color00c8abb0 &from, const Color00c8abb0 &to, float weight)
{
    return Color00c8abb0(u8(clamp(lerp(from.r, to.r, weight) + 0.5f, 0.0f, 255.0f)),
                         u8(clamp(lerp(from.g, to.g, weight) + 0.5f, 0.0f, 255.0f)),
                         u8(clamp(lerp(from.b, to.b, weight) + 0.5f, 0.0f, 255.0f)),
                         u8(clamp(lerp(from.a, to.a, weight) + 0.5f, 0.0f, 255.0f)),
                         lerp(from.intensity, to.intensity, weight));
}

/* Decal (registered: 0xa0 bytes, regs FUN_00e10cd0): the class whose vtable is at 0x16b8450
 * (config/vtables.derived.base.txt; stored by FUN_00c296e0), whose complete
 * destructor is 0xc298a0 (its row named for it, D15), derived from
 * Object016b9108 (the derived classes' vtables hold its slots 2 to 4 and no
 * others). The classes derived from it tail-call that destructor from their
 * own (the files that include this header). The destructor
 * (leaf_00c298a0.cpp, the key function) empties the counted reference at
 * +0x28 by compare-and-swap before the members' and the base's destructors
 * run. Its constructor, inlined in the creator of a derived class
 * (FUN_00b0c790), sets its fields BEFORE the derived class's vptr store
 * (0xb0c8a9 to 0xb0c8fc); the fields not named are not traced further. */
class Decal : public Object016b9108
{
  public:
    /* the reference empty, 31 at +0x30, the 24 bytes from +0x34 cleared
     * (`vmovdqu [rbx+0x34], xmm0; mov qword [rbx+0x44], 0`: the position and
     * the rotation value-initialised, two zero fills made one memset), the four floats at +0x4c, +0x60 and +0x80
     * from the constants at 0x15405c0, 0x15405d0 and 0x15405e0 in one store
     * each, 0.5 at +0x70, 1 at +0x90 */
    Decal(const Name &name)
        : Object016b9108(name), flags(0x1f), position(), rotation(), unknown4c(1.0f),
          unknown50(0.125f), unknown54(1.0f), unknown58(60.0f), unknown60(0.4f), unknown64(1.0f),
          unknown68(1.0f), emissiveIntensity(1.0f), alphathreshold(0.5f),
          color(1.0f, 1.0f, 1.0f, 1.0f), decalMask(1)
    {
    }

    virtual ~Decal();

  public:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28: empty from the constructor */
    int flags; /* +0x30: "flags" (registered): 31 from the constructor */
    /* +0x34: "position" (registered), zero from the constructor; a redhot's
     * set from its anchor (FUN_007d9f00) */
    Float3Data position;
    /* +0x40: "rotation" (registered), three angles, zero from the
     * constructor; a redhot's set from its anchor (FUN_007d9f00) */
    Float3Data rotation;
    float unknown4c; /* +0x4c: 1.0 from the constructor; not traced */
    float unknown50; /* +0x50: 0.125 from the constructor; not traced */
    float unknown54; /* +0x54: 1.0 from the constructor; not traced */
    float unknown58; /* +0x58: 60.0 from the constructor; not traced */
    u8 unknown5c[0x4];
    float unknown60;         /* +0x60: 0.4 from the constructor; not traced */
    float unknown64;         /* +0x64: 1.0 from the constructor; not traced */
    float unknown68;         /* +0x68: 1.0 from the constructor; not traced */
    float emissiveIntensity; /* +0x6c: "emissiveIntensity" (registered): 1.0 from the constructor */
    float alphathreshold;    /* +0x70: "alphathreshold" (registered): 0.5 from the constructor */
    u8 unknown74[0xc];
    Color016b8450 color; /* +0x80: "color" (registered, kind 7) */
    int decalMask;       /* +0x90: "decalMask" (registered): 1 from the constructor */
};

static_assert(sizeof(Decal) == 0xa0, "the registered size of \"Decal\"");

#endif
