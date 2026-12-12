/* src/include/tlg_game_object016c2098.h: the class whose vtable is at
 * 0x016c2098 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2098_H
#define TLG_GAME_OBJECT016C2098_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_rotation.h"

class Object016c20d0;   /* src/game/unknown/leaf_0121e610.cpp */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the class whose vtable is at 0x16c2098
 * (config/vtables.derived.base.txt, stored by FUN_01215b10 FUN_01216120),
 * derived from Object00c1b7f0. Its fields are traced only where its
 * destructor FUN_01216120 uses them: the shape of FUN_00f1a950
 * (leaf_00f1a950.cpp) with the members at this class's offsets;
 * the object at +0x2f8 is released while the int at +0x274 is set; the parts at +0x540 and +0x340, the block at +0x2e0 and the array at +0x2b8 go first of the members, the block at +0x1c0 after the Name. */
class Object016c2098 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01215b10 (func_01225a30.cpp, the unit whose VECTOR_W it reads) */
    Object016c2098(const Name &name);
    virtual ~Object016c2098();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */
  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: a counted reference */

  private:
    /* +0x1c0: an array whose block the destructor releases whole; its
     * element is not traced */
    Array01343a80<u32> array1c0;
    int unknown1d8;      /* +0x1d8: zero from the constructor; not traced */
    Float4 unknown1dc;   /* +0x1dc: ones from the constructor; not traced */
    float unknown1ec;    /* +0x1ec: 1.0f from the constructor; not traced */
    float unknown1f0;    /* +0x1f0: 1.0f from the constructor; not traced */
    Float4 unknown1f4;   /* +0x1f4: ones from the constructor; not traced */
    float unknown204;    /* +0x204: 1.0f from the constructor; not traced */
    u8 unknown208[0x8];  /* +0x208: not stored by the constructor */
    u8 unknown210[0x54]; /* +0x210: zero from the constructor; not traced */
    Name name264;        /* +0x264: set by the constructor, released by the destructor */
    bool unknown268;     /* +0x268: false from the constructor; not traced */
    int unknown26c;      /* +0x26c: -1 from the constructor; not traced */
    int unknown270;      /* +0x270: -1 from the constructor; not traced */
    int active274;       /* +0x274: cleared by the destructor where it is set */
    int unknown278;      /* +0x278: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x280: the array this object is entered in, or null */
    Object016c20d0 *maker;      /* +0x288: the object whose slot 5 made it (FUN_0121e080) */
    /* +0x290: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_0121e080); not traced */
    void FUN_01216580(Context016b4560 *context); /* derived name */

  private:
    void *unknown298; /* +0x298: null from the constructor; not traced */
    void *unknown2a0; /* +0x2a0: null from the constructor; not traced */
    u8 unknown2a8[0x10];
    Array01343a80<Element0101ece0> array2b8; /* +0x2b8: an array of named elements */
    u8 unknown2d0[0x10];
    /* +0x2e0: an array whose block the destructor releases whole; its
     * element is not traced */
    Array01343a80<u32> array2e0;
    Released0101ece0
        *object2f8; /* +0x2f8: released through its slot 3 while the object is active */
    u8 unknown300[0x30];
    Vec4 unknown330;        /* +0x330: zero from the constructor; not traced */
    Object016d6a50 part340; /* +0x340: a member destroyed by FUN_014785c0 */
    Object016d3b48 part540; /* +0x540: a member destroyed by FUN_013d35e0 */
    /* +0x780 to +0x794: single stores (0x1216025 to 0x1216049), the three
     * ints between the two floats not one run of four */
    float unknown780; /* +0x780: zero from the constructor; not traced */
    int unknown784;   /* +0x784: zero from the constructor; not traced */
    int unknown788;   /* +0x788: -1 from the constructor; not traced */
    int unknown78c;   /* +0x78c: 1 from the constructor; not traced */
    float unknown790; /* +0x790: zero from the constructor; not traced */
};

/* derived name: a vector constant's four lanes as plain floats, by value.
 * The value is built in the caller's storage, which the function knows no
 * other pointer reaches, so each 64-bit half of the constant is read once,
 * right before its two 32-bit stores (`mov rax, [W]; mov [rbx+0x4b0], eax;
 * shr rax, 0x20; mov [rbx+0x4b4], eax; mov rax, [W+8]; ...` at 0x1215ee4),
 * where a copy straight into a member reads four 32-bit lanes */
inline Float4 lanes(const Vector4 &src) /* derived name */
{
    return Float4(reinterpret_cast<const Float4Data &>(src));
}

/* the part's constructor (in line in FUN_01215b10): the members in order;
 * the two vectors at +0x170 copied lane by lane from the including unit's
 * VECTOR_W (each 64-bit half read right before its two stores: 0x1215ee4
 * to 0x1215f3d), the two at +0x1b0 set from a copy of it (both halves read
 * first: 0x1215f52 to 0x1215fa3); then the pool made (FUN_002054d0) with
 * bit 1 of its flags cleared and the two parts cleared again */
inline Object016d6a50::Object016d6a50()
    : unknown8(0), unknown10(0), unknown18(0), unknown1c(1.0f), unknown20(0), unknown28(0),
      unknown30(0), unknown38(30.0f), unknown3c(30.0f), unknown40(0), unknownd0(_mm_setzero_ps()),
      unknowne0(VECTOR_W.v), unknownf0(_mm_setzero_ps()), unknown100(VECTOR_W.v), unknown110(),
      unknown150(0), unknown158(0.8f), unknown15c(10.0f), unknown160(0),
      unknown170(lanes(VECTOR_W)), unknown180(lanes(VECTOR_W)), unknown190(0.0f, 0.0f, 0.0f, 0.0f),
      unknown1a0(1.0f)
{
    setLanes(unknown1b0, VECTOR_W);
    setLanes(unknown1c0, VECTOR_W);
    unknown1d0 = 0.0f;
    unknown1d4 = 0.0f;
    unknown1d8 = 0.0f;
    unknown1dc = 0.0f;
    unknown1e0 = 1.0f;
    unknown1f4 = 0;
    pool.make(0, 0);
    pool.get()->flags &= ~2u;
    part50.clear();
    part90.clear();
}

#endif
