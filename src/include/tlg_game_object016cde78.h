/* src/include/tlg_game_object016cde78.h: the class whose vtable is at
 * 0x16cde78 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CDE78_H
#define TLG_GAME_OBJECT016CDE78_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: the type of the object Object016cde78 holds at +0x160.
 * Its constructor copies the including unit's VECTOR_W (func_009f43e0.cpp's,
 * 0x5822b10) to five of its records lane by lane (`mov rax, [0x5822b10];
 * mov rdx, [0x5822b18]`, read once and stored as words: the new object
 * cannot alias the constant) */
extern Type00503fb0 *D_5822338;

/* derived names: the class whose vtable is at 0x16cde78
 * (config/vtables.derived.base.txt, stored by its creator FUN_009a5af0,
 * leaf_009a5af0.cpp, and its destructor FUN_01383cb0), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. Registered as "HomingHandAdjustParam" (FUN_009c42e0, 0x9cc55b,
 * 0x170 bytes, its fields' names and kinds: a value and the int "_DF" after
 * it): the spines and liftOffsetQ are copies of the point at 0x5822b10, the
 * offsets zero, then a counted reference another thread may replace, set in
 * the body to an object of the type at 0x5822338 the registry makes. The
 * destructor is written in the class: it empties the reference first; the
 * complete one, FUN_01383ca0, is a jump to the base-object one,
 * FUN_01383cb0 (the reference emptied, then released with the members, the
 * Name, then the root's destructor in line), and the deleting one,
 * FUN_01383ea0, calls it (cost 485 at the unit stage, over the 225 of a
 * body written in the class). The class has no key function, so the
 * creator's unit emits the vtable with them. */
class Object016cde78 : public Object016b9108 /* derived name */
{
  public:
    Object016cde78(const Name &name)
        : Object016b9108(name), paramInterpTime(0.5f), paramInterpTime_DF(0),
          rootOffset(0.0f, 0.0f, 0.0f, 0.0f), rootOffset_DF(0), spine(Float4Data(VECTOR_W.data())),
          spine_DF(0), spine1(Float4Data(VECTOR_W.data())), spine1_DF(0),
          spine2(Float4Data(VECTOR_W.data())), spine2_DF(0), spine3(Float4Data(VECTOR_W.data())),
          spine3_DF(0), liftOffset(0.0f, 0.0f, 0.0f, 0.0f), liftOffset_DF(0),
          liftOffsetQ(Float4Data(VECTOR_W.data())), liftOffsetQ_DF(0), attachJointScale(1.0f),
          attachJointScale_DF(0), paSpineControl(1.0f), paSpineControl_DF(0),
          handOffset(0.0f, 0.0f, 0.0f, 0.0f), handOffset_DF(0), inertiaAffectPower(0.0f),
          inertiaAffectPower_DF(0), inertiaRecip(10.0f), inertiaRecip_DF(0), inertiaLimitXZ(0.1f),
          inertiaLimitXZ_DF(0), inertiaLimitMinusY(-0.03f), inertiaLimitMinusY_DF(0),
          inertiaLimitPlusY(0.05f), inertiaLimitPlusY_DF(0), paParameter_DF(0)
    {
        homingHandParam.set(D_5945a38->object(Name(), D_5822338));
    }

    /* the reference at +0x160 emptied by compare-and-swap before the
     * members are destroyed (`lock cmpxchg qword [r15], rcx` with rcx 0 at
     * 0x1383ce6) */
    virtual ~Object016cde78()
    {
        homingHandParam.clear();
    }

  private:
    Name defaultName;       /* +0x24: registered "default" */
    float paramInterpTime;  /* +0x28 */
    int paramInterpTime_DF; /* +0x2c */
    Float4 rootOffset;      /* +0x30 */
    int rootOffset_DF;      /* +0x40 */
    u8 unknown44[0xc];
    Float4 spine; /* +0x50 */
    int spine_DF; /* +0x60 */
    u8 unknown64[0xc];
    Float4 spine1; /* +0x70 */
    int spine1_DF; /* +0x80 */
    u8 unknown84[0xc];
    Float4 spine2; /* +0x90 */
    int spine2_DF; /* +0xa0 */
    u8 unknowna4[0xc];
    Float4 spine3; /* +0xb0 */
    int spine3_DF; /* +0xc0 */
    u8 unknownc4[0xc];
    Float4 liftOffset; /* +0xd0 */
    int liftOffset_DF; /* +0xe0 */
    u8 unknowne4[0xc];
    Float4 liftOffsetQ;      /* +0xf0 */
    int liftOffsetQ_DF;      /* +0x100 */
    float attachJointScale;  /* +0x104 */
    int attachJointScale_DF; /* +0x108 */
    float paSpineControl;    /* +0x10c */
    int paSpineControl_DF;   /* +0x110 */
    u8 unknown114[0xc];
    Float4 handOffset;         /* +0x120 */
    int handOffset_DF;         /* +0x130 */
    float inertiaAffectPower;  /* +0x134 */
    int inertiaAffectPower_DF; /* +0x138 */
    float inertiaRecip;        /* +0x13c */
    int inertiaRecip_DF;       /* +0x140 */
    float inertiaLimitXZ;      /* +0x144 */
    int inertiaLimitXZ_DF;     /* +0x148 */
    float inertiaLimitMinusY;  /* +0x14c */
    int inertiaLimitMinusY_DF; /* +0x150 */
    float inertiaLimitPlusY;   /* +0x154 */
    int inertiaLimitPlusY_DF;  /* +0x158 */
    u8 unknown15c[0x4];
    /* +0x160: registered "HomingHandParam" (kind 12) */
    AtomicRef0045c470<Object016b9108> homingHandParam;
    int paParameter_DF; /* +0x168 */
    u8 unknown16c[0x4];
};

#endif
