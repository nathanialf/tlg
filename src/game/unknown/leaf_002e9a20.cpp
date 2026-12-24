/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b2468.h"
#include "tlg_game_query01345900.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived name: whether the query hit something that counts: a fraction
 * within [0, 1] and an object with its int at +0x30 set (0x2e9de8 to
 * 0x2e9e18; the test of FUN_00758bb0 and FUN_00aba240) */
static inline bool isHit(const Object01345900 &query)
{
    const float fraction = query.member10.record20.unknown10;
    if (fraction < 0.0f || fraction > 1.0f)
        return false;
    const Holder0134af20 *holder =
        static_cast<const Holder0134af20 *>(query.member10.record20.unknown78.get());
    return holder && holder->unknown30 != 0;
}

/* derived name: 1 when the way on the ground between the two places is not
 * shorter than the path generator's "frontFullLen"; else whether nothing
 * stands in the direction, from the first place raised by the area
 * information's upper margin (2 at least), over the length that is missing:
 * one query of the world's scene under its reader count; 0 without the area
 * information, read through a copy of the condor's reference to it (0x2e9c42
 * to 0x2e9ccd). A function of its own (inferred): the answer stays an integer
 * over the query's release and is made a float once, 0x2e9eab. */
static int hasHeadSpace(const Object016a8430 *condor, const Float4A &from, const Float4A &to,
                        const Float4A &direction)
{
    const float x = from.x - to.x;
    const float z = from.z - to.z;
    const float frontFullLen = condor->CondorPathGen.get()->frontFullLen;
    const float distance = sqrtf(x * x + z * z);
    if (distance >= frontFullLen)
        return 1;
    const Object016b2468 *area = Ref00503fb0<Object016b2468>(condor->Ai2AreaInformation).get();
    if (!area)
        return 0;
    const float length = frontFullLen - distance;
    const float margin = area->getUpperHeightMargin();
    CommandQueue05938c40 *scene = D_5938c40->queue;
    /* a copy of the place, lane by lane (four dword stores, 0x2e9d4a to
     * 0x2e9d82), its y raised; the end point reads the query's own first row
     * (its x and z come back from the integers stored, 0x2e9d50 and
     * 0x2e9d8d), as FUN_00758bb0 reads both rows */
    Float4A start = from;
    start.y += margin > 2.0f ? margin : 2.0f;
    Object01345900 query;
    query.member10.rotation0 = start;
    query.member10.rotation10 = query.member10.rotation0 + length * Vector0077bac0(direction);
    query.unknown0 = 0x6000000;
    query.unknown4 = 0;
    scene->lockRead();
    scene->query(&query);
    scene->unlockRead();
    return !isHit(query);
}

/* the script C function "CondorCheckAprHeadSpace" (FUN_002212a0 registers
 * it, lea at 0x2229b4): for a condor (first argument), a place, the place it
 * goes to and a direction: whether there is space for its head. Returns 1
 * (the number pushed), or 0 without a condor. */
int FUN_002e9a20(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Float4A from;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &from);
    Float4A to;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &to);
    Float4A direction;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8edb0(&fourth, &direction);
    pushNumber(state, hasHeadSpace(condor, from, to, direction));
    return 1;
}
