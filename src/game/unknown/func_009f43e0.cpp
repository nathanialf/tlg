/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_blend013d43c0.h"
#include "tlg_game_creation.h"
#include "tlg_game_holder01384780.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01384a30.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016cd430.h"
#include "tlg_game_object016cde08.h"
#include "tlg_game_object016cde78.h"
#include "tlg_game_vector.h"

/* derived names: FUN_009f43e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt; VECTOR_Z at 0x58224c0 and VECTOR_W at
 * 0x5822b10 lie apart from the others), then, in this order, 2 names from
 * strings, each registered with Name's destructor (0x1331800); a locked
 * array of counted references (0x1384a30); two event flags' holders
 * (0x1384780) and a semaphore's (0x13847b0), whose handles FUN_009c2c80,
 * FUN_0059cc80 and FUN_010ef520 use; two mutexes (0x13847e0) those functions
 * lock; an empty counted reference that other functions replace by
 * compare-and-swap (0x1346b00); and a name looked up and added (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15a2910[14];

Name D_58237e0(D_15cb5dd, false);
Name D_58237e4(D_15cb5e6, false);
Object01384a30 D_58222d8;
Holder01384780 D_5823548;
Holder01384780 D_5823558;
Holder013847b0 D_5823568;
Mutex013847e0 D_5823570;
Mutex013847e0 D_5823588;
AtomicRef0045c470<Object016b9108> D_58235a0;
Name D_5822458(D_15a2910, true);

Object016cd430::Object016cd430(const Name &name)
    : Object016b9108(name), alignFlags(0), flags(1), itemType(0), itemTypeStr("Default", false),
      unknown34(1), unknown38(0), unknown40(VECTOR_Z), aimToArmLowAxis(4), aimInfluence(1.0f),
      identifier(0), subID(0), unknown60(1), name64("jt_AttachA", false), unknown68(2), unknown6c(0)
{
}

/* the record of the class's type, "PaAttr" (FUN_00991fe0 registers it,
 * 0x99530d), left for Object016b9108's constructor (`mov rax, [0x5822300];
 * mov [0x59458a8], rax` before the constructor's call, 0x991ec0) */
extern Type059458a8 *D_5822300;

/* derived name: the creator of Object016cd430, FUN_00991bf0's shape (the
 * factory FUN_00991fe0 registers, lea at 0x9952fa), in this file for the
 * VECTOR_Z it copies (this unit's, at 0x58224c0): the object's 0x70 bytes
 * allocated, the creation lock taken, the type's record left, and the
 * object constructed in place: the root's constructor (0xcb6310) out of
 * line, the rest inlined */
Object016b9108 *FUN_00991dd0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cd430));
    D_59458a4.lock();
    D_59458a8 = D_5822300;
    return new (memory) Object016cd430(name);
}

Object016cd3f8::Object016cd3f8(const Name &name)
    : Object016b9108(name), enableDistanceCheck(1), enableCoordinateCorrection(0), isWristPos(1),
      allowPAOverwrite(0), enableLimit(0), absoluteRatio(0.0f), ikBlend(1.0f), aliveTime(0.0f),
      wristModifyAxis(2), wristModifyInfluence(1.0f), maxDistance(2.0f),
      pivot(0.0f, 0.0f, 0.0f, 0.0f), detachMask(VECTOR_Z), influence(1.0f), unknown74(0),
      unknowna0(0)
{
    flags16 |= 1;
}

/* derived name: the record of Object016cd3f8's type ("HomingHandTarget"),
 * left for Object016b9108's constructor (`mov rax, [0x58222f8]; mov
 * [0x59458a8], rax` before the constructor's call, 0x991ce0) */
extern Type059458a8 *D_58222f8;

/* derived name: the creator of Object016cd3f8, of FUN_002188b0's shape and
 * signature (the first argument is not used), in this file for the VECTOR_Z
 * it copies: the object's 0xb0 bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00991bf0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cd3f8));
    D_59458a4.lock();
    D_59458a8 = D_58222f8;
    return new (memory) Object016cd3f8(name);
}

Object016cdd18::Object016cdd18(const Name &name) : Object016b9108(name), unknown80(0) {}

/* derived name: a direction moved toward another by a weight, lane by lane, w the start's: each lane is worked out whole
 * ahead of the next (0x112b030 to 0x112b056, 0x9f41d4 to 0x9f4252). The start is read lane by lane as it is used
 * (0x112b01c, 0x112b048, 0x112b05a, 0x112b06c, 0x112b07e). The end is a value: INFERRED from FUN_0112ac60's second use,
 * where the registers of the twelve lanes (0x112b997 to 0x112b9d9) are those of an end read whole ahead of its start.
 * Object016cdd18::Param::lerp() below is its one user, for both directions. */
static inline Float4A lerpDirection(const Float4A &from, Float4A to, float weight)
{
    return Float4A((to.x - from.x) * weight + from.x, (to.y - from.y) * weight + from.y,
                   (to.z - from.z) * weight + from.z, from.w);
}

/* derived name: a pivot's settings a weight of the way to another's: a value of its own, made with the defaults.
 * INFERRED: the base has it at no address and in line at four places: FUN_0112bcd0 (0x112bfe1 to 0x112c106),
 * FUN_0112ac60 twice, with a constant weight (from 0x112afc5 and up to 0x112baed), and FUN_009f38d0 (from 0x9f4170). At each
 * of them the defaults of ofs to neckMoveSpeed stand as one store of 32 bytes and those of bank and yaw do not: the
 * dead store pass over this body by itself, whose look-back ends between the two; taken in line in the caller's own
 * unit no default is left. So it is a function of another unit, here its class's. */
Object016cdd18::Param Object016cdd18::Param::lerp(const Param &to, float weight) const
{
    Param result;
    result.choice = lerpDirection(choice, to.choice, weight);
    result.tip = lerpDirection(tip, to.tip, weight);
    result.bank = lerp013d43c0(bank, to.bank, weight);
    result.yaw = lerp013d43c0(yaw, to.yaw, weight);
    result.ofs = lerp013d43c0(ofs, to.ofs, weight);
    result.pitchLimit = lerp013d43c0(pitchLimit, to.pitchLimit, weight);
    result.yawLimit = lerp013d43c0(yawLimit, to.yawLimit, weight);
    result.upLimit = lerp013d43c0(upLimit, to.upLimit, weight);
    result.downLimit = lerp013d43c0(downLimit, to.downLimit, weight);
    result.frontLimit = lerp013d43c0(frontLimit, to.frontLimit, weight);
    result.backLimit = lerp013d43c0(backLimit, to.backLimit, weight);
    result.neckMoveSpeed = lerp013d43c0(neckMoveSpeed, to.neckMoveSpeed, weight);
    result.headRotSpeed = lerp013d43c0(headRotSpeed, to.headRotSpeed, weight);
    return result;
}

/* derived name: the record of Object016cdd18's type, left for
 * Object016b9108's constructor (`mov rax, [0x5822428]; mov [0x59458a8],
 * rax` before the constructor's call, 0x9b63e0) */
extern Type059458a8 *D_5822428;

/* derived name: the creator of Object016cdd18, of FUN_002188b0's shape and
 * signature (the first argument is not used), in this file for the VECTOR_W
 * it copies: the object's 0x90 bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_009b62f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cdd18));
    D_59458a4.lock();
    D_59458a8 = D_5822428;
    return new (memory) Object016cdd18(name);
}

Object016cd4d8::Object016cd4d8(const Name &name) : Object016b9108(name)
{
    unknown30 = VECTOR_W;
    unknown40 = 0;
    unknown50 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
    unknown60 = 0;
    unknown70 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
    planeAngleLimits_DF = 0;
    unknown84 = 45.0f;
    unknown88 = 0;
}

/* derived name: the record of Object016cd4d8's type, left for
 * Object016b9108's constructor (`mov rax, [0x5822318]; mov [0x59458a8],
 * rax` before the constructor's call) */
extern Type059458a8 *D_5822318;

/* derived name: the creator of Object016cd4d8, of FUN_002188b0's shape and
 * signature (the first argument is not used), in this file for the VECTOR_W
 * it copies: the object's 0x90 bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_009957e0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cd4d8));
    D_59458a4.lock();
    D_59458a8 = D_5822318;
    return new (memory) Object016cd4d8(name);
}

Object016cd510::Object016cd510(const Name &name) : Object016b9108(name)
{
    unknown30 = VECTOR_W;
    unknown40 = 0;
    unknown50 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
    unknown60 = 0;
}

/* derived name: the record of Object016cd510's type, left for
 * Object016b9108's constructor (`mov rax, [0x5822320]; mov [0x59458a8],
 * rax` before the constructor's call) */
extern Type059458a8 *D_5822320;

/* derived name: the creator of Object016cd510, of FUN_002188b0's shape and
 * signature (the first argument is not used), in this file for the VECTOR_W
 * it copies: the object's 0x70 bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_009959a0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cd510));
    D_59458a4.lock();
    D_59458a8 = D_5822320;
    return new (memory) Object016cd510(name);
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5822340]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5822340;

/* derived name: the creator of Object016cde78, of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x170 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the class's own inlined after it. */
Object016b9108 *FUN_009a5af0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cde78));
    D_59458a4.lock();
    D_59458a8 = D_5822340;
    return new (memory) Object016cde78(name);
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5822430]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5822430;

/* derived name: the creator of Object016cde08, of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x1d0 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the class's own inlined after it. */
Object016b9108 *FUN_009b64b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cde08));
    D_59458a4.lock();
    D_59458a8 = D_5822430;
    return new (memory) Object016cde08(name);
}
