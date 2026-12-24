/* src/include/tlg_game_fade013d2490.h: the types the fading state of fifteen
 * units of the game region reads (docs/TARGETS.md), read from the bytes of
 * FUN_013d2490 and its fourteen copies. Every name here is derived. */
#ifndef TLG_GAME_FADE013D2490_H
#define TLG_GAME_FADE013D2490_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013cfb60.h"
#include "tlg_game_object01476130.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_vector.h"
#include "tlg_game_rotation.h"

/* derived names: an entry of the fader's own array at +0x18, 0x80 bytes,
 * whose int at +0x40 the update clears. Its constructor (inlined into each
 * unit's resize of an array of them, FUN_013d28a0 and its copies) stores
 * every field but the padding in member order: two frames, the int, two
 * copies of the unit's VECTOR_W and 1.0f at +0x70. The rotation at +0x50 is
 * a Float4A, the pose's own type (FUN_013d4610 copies the one into the
 * other as one object, 0x13cf9bf/0x13cf9c8): VECTOR_W is stored into it
 * whole in the body, as Frame016c1128's constructor stores its rotation,
 * and the fields after it follow in order (0x13d2962 to 0x13d2976). */
struct FadeEntry013d2490 { /* derived name */

    FadeEntry013d2490() : unknown40(0)
    {
        _mm_store_ps(&unknown50.x, VECTOR_W.v);
        unknown60 = VECTOR_W.v;
        unknown70 = 1.0f;
    }

    Frame016c1128 unknown0;  /* +0x0 */
    Frame016c1128 unknown20; /* +0x20 */
    int unknown40;           /* +0x40 */
    Float4A unknown50; /* +0x50: VECTOR_W from the constructor, a rotation from FUN_013d4610 */
    Vec4 unknown60;    /* +0x60: VECTOR_W from the constructor */
    float unknown70;   /* +0x70: 1.0f from the constructor */
};

/* derived names: an entry of the target's array, 0xa0 bytes, whose int at
 * +0x90 the update clears */
struct FadeTargetEntry013d2490 { /* derived name */
    u8 unknown0[0x4];
    /* +0x4: bit 0 set, the fade's update moves the entry by the whole of it
     * (weight 1.0f, FUN_013d0470: `test byte [rcx+r8+4], 1` at 0x13d05f5) */
    u8 unknown4;
    u8 unknown5[0x3];
    float length; /* +0x8: the length of its pose's position (the rigs' constructors) */
    int parent;   /* +0xc: the target's index of its bone's parent, the count for a root */
    /* +0x10 to +0x4f: the two frames at +0x50 and +0x70 as they stood before the rig's update
     * wrote them again (FUN_01212a70: four aligned 16-byte copies per entry). FUN_00fbc9b0 takes
     * the first one's position as the point a limb reaches for (0xfbca16) and gives its rotation
     * to the fade's own entry (0xfbcf67 to 0xfbcf81); FUN_00f6c0c0 copies the 12th entry's
     * rotation, FUN_00f6c190 the 16th's */
    Frame016c1128 unknown10;
    Frame016c1128 unknown30;
    /* +0x50: the pose's frame, its position written by FUN_013ce2d0 and its rotation by FUN_013ce660
     * (FUN_013d1440); copied whole into a local by FUN_013d0470 (0x13d1212..0x13d1226: two whole
     * moves into one object at -0x80, kept in memory as the rotation's address is passed on) */
    Frame016c1128 unknown50;
    Frame016c1128 unknown70; /* +0x70: a pose, its rotation turned to w not negative (takePose) */
    int unknown90;           /* +0x90 */
    u8 unknown94[0xc];
};

struct FadeTarget013d2490 {           /* derived name */
    FadeTargetEntry013d2490 *entries; /* +0x0 */
    u8 unknown8[0x10];
    int count; /* +0x18: read again each pass (`movsxd rax, [r8+0x18]`) */
    u8 unknown1c[0xc];
    int *unknown28;      /* +0x28: per entry, the index of its pose (FUN_013d4610) */
    unsigned indexCount; /* +0x30: the indices' count, searched unsigned (FUN_013ce050) */
};

/* derived names: the object at +0x2f0 of the model: its second base, at
 * +0x190 (the call goes through that base's vtable, `add rdi, 0x190; call
 * [rax+8]`), answers by its slot 1 whether the fade is held; two lengths
 * (FUN_00f6b880, FUN_00f6b8e0). Its first base is not traced. */
class FadeSourceBase00f6b880 /* derived name */
{
  public:
    virtual ~FadeSourceBase00f6b880();

  private:
    u8 unknown8[0x188];
};

class FadeHold00f6b880 /* derived name */
{
  public:
    virtual void unknown0();
    virtual int unknown1();
};

class FadeSource00f6b880 : public FadeSourceBase00f6b880, public FadeHold00f6b880 /* derived name */
{
  public:
    u8 unknown198[0xe8];
    float unknown280; /* +0x280: read by FUN_00f66cb0 */
    u8 unknown284[0x34];
    float unknown2b8; /* +0x2b8: read by FUN_00f66cb0 */
    u8 unknown2bc[0x264];
    float unknown520; /* +0x520 */
    u8 unknown524[0x34];
    float unknown558; /* +0x558 */
    u8 unknown55c[0x6c];
    float unknown5c8; /* +0x5c8: handed to slot 7 by FUN_00f6b4a0 */
    u8 unknown5cc[0x114];
    int unknown6e0; /* +0x6e0: handed to slot 7 by FUN_00f6b4a0 */
    u8 unknown6e4[0x75c];
    float unknowne40; /* +0xe40: half and half a fade's weight (FUN_00f69fe0) */
    u8 unknowne44[0xeb8];
    int unknown1cfc; /* +0x1cfc: nonzero, FUN_00f66cb0's weight is 1 */
};

/* derived names: a listener of the model, told of a fading state through
 * slot 2 or slot 5 (FUN_00f50140 and FUN_00f50740, and their copies in
 * other units: one of each per unit); the other slots are not traced */
class FadeListener013d4610 /* derived name */
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(void *source); /* derived name */
    virtual void slot3(void *source); /* derived name: the listener comes into use (FUN_00f507f0) */
    virtual void
    slot4(void *source); /* derived name: the listener goes out of use (FUN_00f501f0) */
    virtual void slot5(void *source); /* derived name */
    virtual void slot6();
    /* slot 7: slot 8's twin for the other fading state (FUN_00f501f0: `call
     * [rax+0x38]`) */
    virtual int slot7(void *source, float unknown10); /* derived name */
    /* slot 8: the references of the model to update, one bit each, given the
     * entry's float (FUN_00f507f0: `call [rax+0x40]`) */
    virtual int slot8(void *source, float unknown10); /* derived name */
    /* slots 9 and 10: the lengths of the entry's float's rise and fall, zero
     * for at once (FUN_00f501f0: `call [rax+0x48]`, `call [rax+0x50]`) */
    virtual float slot9();  /* derived name */
    virtual float slot10(); /* derived name */
    /* slot 11: nonzero while the listener holds the fade (`call [rax+0x58]`) */
    virtual int slot11(); /* derived name */
};

/* derived name: an entry of 24 bytes of the model's listeners, the listener
 * at +0x8 */
struct FadeListenerEntry013d4610 { /* derived name */
    u8 unknown0[0x8];
    FadeListener013d4610 *listener; /* +0x8 */
    float
        unknown10; /* +0x10: the listener's level, 0 to 1 (FUN_00f501f0); handed to its slots 7 and 8 */
    u8 unknown14[0x4];
};

struct FadeFrame0140ef50; /* derived name (leaf_0140ef50.cpp) */

class HomingHandTarget; /* tlg_game_object016b9108_inline.h */

/* derived names: an edge of the model, 0xe0 bytes: its position first (FUN_00f844f0
 * reads x, y and z and copies w), a counted reference to its target at +0x88, made
 * the first time it is asked for (FUN_00f7c7a0). The rest is not traced. */
struct Edge00f7c7a0 {    /* derived name */
    Float4Data position; /* +0x0 */
    u8 unknown10[0x78];
    AtomicRef0045c470<HomingHandTarget> target; /* +0x88 */
    u8 unknown90[0x50];
};

/* derived names: what the models of every fading state have in common, the
 * skeleton; each unit's states read the rest of their own model's class */
struct FadeModelBase013d4610 : Object00c1b7f0, Object013cd320 { /* derived name */

    /* the pose of an index, the model read before the index (FUN_013ce050:
     * `mov rcx, [r15+8]` before `mov rbx, [r14+0x28]`) */
    const Transform00c14000 &pose(int index) const /* derived name */
    {
        return poses[index].transform;
    }

    u8 unknown194[0x1c0 - 0x194]; /* +0x194: in the tail padding of Object013cd320 */
};

struct FadeModel013d4610 : FadeModelBase013d4610 { /* derived name */
    /* +0x1c0 to +0x1cc: two weights, each with the most degrees it may turn
     * (FUN_01447490 reads the four as floats, 0x14477a6, 0x1447c2b and
     * 0x1447d3b). +0x1c4 is also the word of the fading states of
     * func_01025ef0.cpp and func_012766f0.cpp, its address kept at the
     * state's +0x50 (FUN_013f18d0, FUN_014836d0) */
    float unknown1c0;
    float unknown1c4;
    float unknown1c8;
    float unknown1cc;
    u8 unknown1d0[0x14];
    /* +0x1e4: one word per fading state of func_01000ba0.cpp, each keeping
     * its word's address at its +0x50 (0xff688c: +0x1e4, 0xff879c: +0x1e8,
     * 0xffde8f: +0x1ec) */
    u32 unknown1e4[3];
    u8 unknown1f0[0x4];
    /* +0x1f4, +0x1f8, +0x200, +0x204, +0x21c, +0x220: one word per fading
     * state of func_00fbaaf0.cpp, each keeping its word's address at its
     * +0x50 (FUN_00fbaaf0 to FUN_00fbb270) */
    u32 unknown1f4[2];
    u8 unknown1fc[0x4];
    u32 unknown200[2];
    u8 unknown208[0x14];
    u32 unknown21c[2];
    u8 unknown224[0x250 - 0x224];
    FadeFrame0140ef50 *frame250; /* +0x250: two rows copied out whole by FUN_0140ef50 */
    Object013cfb60 *unknown258;  /* +0x258: the object whose references the fading states update */
    Object01476130
        *unknown260; /* +0x260: the object the fading states of leaf_012123a0.cpp update */
    /* +0x268: the four references the fading states hand to that object's
     * first four setters, one per bit of the flags at +0x2a8 */
    AtomicRef0045c470<Object016b9108> unknown268[4];
    u8 unknown288[0x8];
    Array05943280<FadeListenerEntry013d4610> listeners; /* +0x290 */
    int flags2a8; /* +0x2a8: the references to update, the listeners' slot 8 results */
    u8 unknown2ac[0x24];
    /* +0x2d0, +0x2d4: two weights of the pointing camera's use, the greater
     * kept by FUN_01015050 (0x10151a1), each tested against 1e-5 by
     * FUN_0100e3e0 (0x100e448, 0x100e462) */
    float unknown2d0;
    float unknown2d4;
    u8 unknown2d8[0x18];
    FadeSource00f6b880 *source; /* +0x2f0 */
    u8 unknown2f8[0x4f0 - 0x2f8];
    /* +0x4f0: one edge per kind of hang target (FUN_00f846e0 hands the model to
     * FUN_00f844f0, which reads the edge of a side, and to FUN_00f7c7a0, which
     * makes the edge's target; FUN_00f7ca60 takes the entry at +0x4f0 + side * 0xe0) */
    Edge00f7c7a0 edges[4];
};

struct FadeClock013d2490 { /* derived name */
    u8 unknown0[0x14];
    float step; /* +0x14: divided by the fade's length */
};

class FadeElement016d7b30; /* derived name (below) */

/* derived names: the owner of a unit's fading states, over the unit's own
 * model: the rig, whose class below has the same two slots, the model at
 * +0x8 and, in the rigs, the target at +0x40. FUN_010532f0 calls the second
 * with its state (0x105be7d to 0x105be87: `call [rax+8]`, rsi the state) */
template <class Model> struct FadeOwnerOf {                      /* derived name */
    virtual FadeElement016d7b30 *findElement(const int *id) = 0; /* derived name */
    virtual void slot1(void *argument) = 0;                      /* derived name */

    Model *model; /* +0x8: the model its fading states are made with (FUN_013d6f30) */
    float length; /* +0x10: times the fade's level, the time of its ease (FUN_013d0470) */
    u8 unknown14[0xc];
    FadeClock013d2490 *clock; /* +0x20 */
    /* +0x28: the fading states it made, each appended once constructed
     * (FUN_013d6f30: the count at +0x30, the capacity at +0x34) */
    Array01343a80<void *> made28;
    FadeTarget013d2490 *target; /* +0x40 */
};

struct FadeOwner013d2490 : FadeOwnerOf<FadeModel013d4610> { /* derived name */
};

/* The fading state itself is one class per unit, each with its own vtable
 * and its own copies of the members (the unit's vector constants differ):
 * Object016d3908 (tlg_game_object016d3908.h) and the fourteen like it, one
 * header each. Each holds its unit's entries (FadeEntry013d2490 under the
 * unit's own element type: the base holds one resize of an array of them
 * per unit, FUN_013d28a0 and its copies in the linkonce stretch, each
 * building its elements from its own unit's VECTOR_W). */

/* derived name: a rotation made unit in place, the identity where its
 * length is under VECTOR_EPSILON's lane (FUN_013d0470's bit 2 and its
 * copies: the length and its inverse square root by `vrsqrtss`, the unit
 * rotation's lanes picked against VECTOR_W, 0x13d122a..0x13d130b; its unit
 * object is its own, laid out before the caller's: `vmovaps [rbp-0x40]`
 * with the caller's point at -0x50). Each lane is picked into a four-float
 * object and the rotation assigned from it whole: the four lanes read as
 * integers, the first by a branch (`mov eax, [VECTOR_W]` or `vextractps
 * eax, xmm7, 0` at 0x13d12bd..0x13d12c5), the others through the chosen
 * address, then stored in a row (0x13d1302..0x13d130b) */
static inline void normalizeRotation(Float4A &rotation)
{
    const Vector4 q(rotation);
    const float length2 = dot4(q.v, q.v);
    const float length = sqrtf(length2);
    const Vector4 lengths(length, length, length, length);
    bool shorter[4]; /* derived name */
    for (int i = 0; i < 4; ++i)
        shorter[i] = lane(lengths.v, i) < lane(VECTOR_EPSILON.v, i);
    const float inverse = 1.0f / sqrtf(length2);
    const Vector4 unit(lane(q.v, 0) * inverse, lane(q.v, 1) * inverse, lane(q.v, 2) * inverse,
                       lane(q.v, 3) * inverse);
    Float4A chosen; /* derived name */
    for (int i = 0; i < 4; ++i)
        chosen[i] = lane(shorter[i] ? VECTOR_W.v : unit.v, i);
    rotation = chosen;
}

/* derived name: a frame takes the model's pose of the index, position then
 * rotation (each read again from the skeleton's poses: a vector stored may
 * alias the pointer), the rotation turned to w not negative (FUN_013d2570,
 * FUN_013d1440, FUN_013fccf0 and their copies) */
inline void takePose(Frame016c1128 &frame, const Object013cd320 &skeleton,
                     int index) /* derived name */
{
    frame.unknown0 = skeleton.poses[index].transform.position;
    frame.unknown10.xyzw = skeleton.poses[index].transform.rotation.xyzw;
    makeWPositive(frame.unknown10.xyzw);
}

/* derived names: an element of the rig's array at +0x28: deleted through
 * its slot 1 (the deleting destructor) by the rig's destructor, found by the
 * int at +0x30 (FUN_013d4a40) */
class FadeElement016d7b30 /* derived name */
{
  public:
    virtual ~FadeElement016d7b30();
    virtual void slot2(); /* derived name */
    virtual void slot3(); /* derived name */
    /* slots 4 to 6, called in this order each update with the element's
     * index given to slot 5 (FUN_013d5f10) */
    virtual void slot4();          /* derived name */
    virtual void slot5(int index); /* derived name */
    virtual void slot6();          /* derived name */

    u8 unknown8[0x28];
    int id; /* +0x30 */
};

/* derived names: the class whose vtable is at 0x16d7b30
 * (config/vtables.derived.base.txt names it), the base of the fifteen rigs.
 * The vtable has two slots, both the pure-virtual import (R_X86_64_64 at
 * 0x16d7b40 and 0x16d7b48): the two pure functions and no virtual destructor,
 * which the rigs declare (their slots 2 and 3, 0x13d15f0 and 0x13d1730 in
 * 0x16d3988). The link folded RefHolder013974c0's identical two-pure vtable into
 * it (tlg_game_object016cc6c0.h: the base at +0x28 that 0x13974c0, 0x1397570,
 * 0xb40050 and 0xb42e30 destroy, a counted reference at +0x8 of its own;
 * the `merges` row of config/vtables.derived.base.txt). Its
 * constructor is inlined into the rigs' (FUN_013ce050: the model at +0x8,
 * 0 at +0x10, 0.5f twice from +0x14, the ints from +0x1c and the array
 * cleared as one 28-byte zero, the array's lock word made free at +0x3c), its
 * destructor releases the array's block after its vptr store (FUN_013d1600).
 * The fields from +0x10 to +0x20 are read from FUN_01212a70. */
class Object016d7b30 /* derived name */
{
  public:
    explicit Object016d7b30(FadeModel013d4610 *model)
        : model(model), unknown10(0.0f), unknown14(0.5f), unknown18(0.5f), unknown1c(0), layer(0)
    {
    }

    /* the rigs' slot 0 (FUN_013d4a40, one body in every vtable): the element
     * whose id is the one pointed at, or null */
    virtual FadeElement016d7b30 *findElement(const int *id) = 0; /* derived name */
    /* the rigs' slot 1 (FUN_013d0450 and its copies) */
    virtual void slot1(void *argument) = 0; /* derived name */

  protected:
    ~Object016d7b30() {}

  public:
    FadeModel013d4610 *model; /* +0x8 */
    /* +0x10: the rig's level, 0 to 1, a float: FUN_01212a70 stores it from xmm0
     * (`vmovss [r15+0x10], xmm0` at 0x1212c42), stores 1.0f (0x3f800000 at 0x1212c73) and
     * reads it back with `vmovss` (0x1212d16). The rigs' constructors store its zero alone
     * and the two 0.5f after it as one 8-byte store (0x13ce07c, 0x13ce084; D113). */
    float unknown10;
    float
        unknown14; /* +0x14: the length of the level's rise (FUN_01212a70 divides the step by it) */
    float unknown18; /* +0x18: the length of its fall */
    /* +0x1c: cleared again at the end of the rig's constructor; the mode: 0 off, 1 rising,
     * 2 full, 3 falling (FUN_01212a70's switch; FUN_013d5f10 sets the layer's state from it) */
    int unknown1c;
    /* +0x20: the model's layer, the set's element of the skeleton's id or the set's own, found
     * again at each update (FUN_01212a70: `mov [r15+0x20], rax` at 0x1212ae6) */
    Rate00f707b0 *layer;                           /* derived name */
    Array01343a80<FadeElement016d7b30 *> elements; /* +0x28 */
};

/* derived names: the layout of the fifteen classes whose slot 1 (FUN_013d0450
 * and its copies) calls FUN_013d1440 or its unit's copy, one class per unit:
 * the model at +0x8 and the target at +0x40 */
class FadeRig013d1440 : public Object016d7b30 /* derived name */
{
  public:
    FadeRig013d1440(FadeModel013d4610 *model, FadeTarget013d2490 *target)
        : Object016d7b30(model), target(target)
    {
    }

    /* the rigs' slots 2 and 3 (0x13d15f0, 0x13d1730 in 0x16d3988) */
    virtual ~FadeRig013d1440() {}

    FadeTarget013d2490 *target; /* +0x40 */
};

#endif
