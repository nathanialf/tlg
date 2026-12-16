/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array01343a80.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b2430.h"
#include "tlg_game_object016b2468.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* The file of 0xa7c0c0..0xa83430 (FUN_00a7cc90, the constructor FUN_00a7d7e0, FUN_00a82fc0, this
 * initializer; the appends' instances after it). derived names: FUN_00a83430 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5828e00(D_15cb5dd, false);
Name D_5828e04(D_15cb5e6, false);
Name D_5828e08(D_15ca420, false);

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived names: FUN_00a7cc90: of the records at +0x60 (Ai2DistanceInformation,
 * one per ray), the one whose ray (the vector at +0x40 turned about the axis
 * at +0x30 by the record's angle) makes the least angle with the direction
 * from the point at +0x50 to `point` on the ground; from it the records
 * half the divide count ahead of it and behind it (modulo the count at
 * +0x28), those past half a turn (or one step) dropped from both lists, and
 * their distances appended to `right` and `left`. 0 with no records, else 1. */
// NONMATCHING: 26/679, 3036 bytes for 2543, in a module with this file and the constructor's other units (round
// 1888E): the blocks are the base's in order (the count kept from the top and converted unsigned after the loop,
// 0xa7ce6c), but the base hands the append record60's slot itself (0xa7d010: `lea rsi, [rcx+rax*8]`, then call
// 0xa83630), where the layer's at() gives the object and a new reference is made and released around each append.
// With the appends' instances in this file the stage before the link inlines both appends here (their reference
// argument a temporary of this function, an alloca) and keeps the two local arrays' destructors as calls of the
// shared one (0x134f620), where the base calls the append (two sites) and runs both destructors in line
// (0xa7d45b..0xa7d651). Lead: the layer's element as the base sees it (the append taking the slot's own
// reference type), a header-wide model question.
int Object016b2430::FUN_00a7cc90(const Float4 *point, Array01343a80<float> *right,
                                 Array01343a80<float> *left)
{
    RefArray0134f620<Object016b23f8> ahead;
    RefArray0134f620<Object016b23f8> behind;
    const int count = record60.size();
    if (count <= 0)
        return 0;
    const Float4A flat(point->x - unknown50.x, 0.0f, point->z - unknown50.z, point->w);
    const Vec4 toward = normalized(flat);
    float best = 360.0f;
    int nearest = 0;
    for (int i = 0; i < count; ++i) {
        Object00206a90 rotation;
        FUN_00206950(&rotation, unknown30.x, unknown30.y, unknown30.z, record60.at(i)->angle);
        Float4A direction;
        FUN_01343bb0(&direction, unknown40, rotation.rotation);
        const float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        const float scale =
            lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        const float cosine = (direction.x * lane(toward, 0) + direction.y * lane(toward, 1) +
                              direction.z * lane(toward, 2)) *
                             scale;
        const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
        if (angle < best) {
            best = angle;
            nearest = i;
        }
    }
    const float step = 360.0f / (float)record60.size();
    const unsigned half = unknown28 / 2;
    for (unsigned i = 0; i <= half; ++i) {
        ahead.push(Ref00503fb0<Object016b23f8>(record60.at((nearest + i) % unknown28)));
        behind.push(
            Ref00503fb0<Object016b23f8>(record60.at((nearest - i + unknown28) % unknown28)));
    }
    const float limit = step > 180.0f ? step : 180.0f;
    for (int i = ahead.size() - 1; i >= 0; --i) {
        if ((float)i * step > limit) {
            ahead.removeAt(i);
            behind.removeAt(i);
        }
    }
    for (unsigned i = 0; i < ahead.size(); ++i)
        right->push(ahead.at(i)->distance);
    for (unsigned i = 0; i < behind.size(); ++i)
        left->push(behind.at(i)->distance);
    return 1;
}

/* FUN_00a7d7e0, the constructor (tlg_game_object016b2468.h): the members in
 * line but the one at +0x280 (FUN_0134b220); then the values the
 * registration names set, the results dropped and the distance list
 * emptied (0x138c8d0 with 0); the entries and the block made for `divide`;
 * four times a ray for each of the arrays at +0x78 and +0x90, each given
 * `divide` new distance records (the records' list emptied in line first);
 * then `divide` distance records into the list at +0x138, and the rest of
 * the values */
// NONMATCHING: 3610 bytes for 3642 in a module with leaf_0134f620, func_00c15880, leaf_00cbc5a0, leaf_013455b0,
// leaf_0134b220, leaf_00d66e30, leaf_0139e0d0, leaf_00cb65f0, func_00c14bc0, float4_points, leaf_00a7d680 and leaf_002bc5b0 (the last for a caller of 0x138c8d0 with another size, which keeps
// its argument as the base does: `xor esi, esi`). The rays and the records are the base's instruction for
// instruction (round 1884E): with the appends' instances in this unit the stage before the link knows they leave
// the reference and the name alone, so each record's release reads the count through the raise's address, the
// append is called from two sites and the name's release folds. The two points are zeroed by memset (round
// 1886E): MemCpyOpt merges the two into one 32-byte memset through the member's own address, the init list's
// value, so `lea rbx, [r13+0x50]` comes before the call at +0x280 as in the base (set() gave field stores whose
// address folds into `[r13+0x50]`). Left, the registers only: the base keeps `this` in r12 at the outer loop's
// latch and through the tail, spilled at the entry (`mov [rbp-0x80], r13` after `mov r13, rdi`: the stack
// sibling's copy in the loop, hoisted to the def), and the outer counter in its slot throughout (`mov rax,
// [rbp-0x88]; inc eax; mov [rbp-0x88], rax`); ours gives r12 to the counter at the latch and the loop's head,
// spills `this` before the loop, reloads it after, and holds the tail loop's record address in r12 (`lea r12,
// [rbp-0x70]`, rematerialized at each call in the base)
Object016b2468::Object016b2468(const Name &name) : Object016b9108(name), unknown3a0(0)
{
    name24 = Name();
    unknown28 = 0;
    divideLevel = 8;
    divide = std::max(divideLevel * 4, 4);
    range = 10.0f;
    restartDistance = 0.1f;
    memset(&unknown50, 0, sizeof(unknown50));
    memset(&unknown60, 0, sizeof(unknown60));
    referencef8.clear();
    reference100.clear();
    references108.Object0134f620::clear(0);
    restartRequest = 0;
    isNarrow = 0;
    isClose = 0;
    isFailure = 0;
    safeAverage = 7.0f;
    excludeRight = 0;
    excludeLeft = 0;
    safetyMargin = 1.0f;
    heightUnder = unknown50.y;
    heightUpper = unknown50.y;
    upperHeightMargin = 2.5f;
    underHeightMargin = 0.25f;
    unknown48 = 0;
    unknown160.set(0, 0, 0, 0);
    entriesa8 = new Member013455b0[divide];
    blockb0 = new u32[divide];
    Ref00503fb0<Object016b2430> ray;
    for (int i = 0; i < 4; ++i) {
        ray.set(static_cast<Object016b2430 *>(FUN_00cbc5a0(D_5945a38, D_5828c80, Name(), 0)));
        ray.get()->record60.removeAll();
        for (unsigned j = 0; j < divide; ++j)
            ray.get()->record60.push(Ref00503fb0<Object016b23f8>(
                static_cast<Object016b23f8 *>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0))));
        references78.push(ray);
        ray.set(static_cast<Object016b2430 *>(FUN_00cbc5a0(D_5945a38, D_5828c80, Name(), 0)));
        ray.get()->record60.removeAll();
        for (unsigned j = 0; j < divide; ++j)
            ray.get()->record60.push(Ref00503fb0<Object016b23f8>(
                static_cast<Object016b23f8 *>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0))));
        references90.push(ray);
    }
    references138.Object0134f620::clear(0);
    for (unsigned j = 0; j < divide; ++j)
        references138.push(Ref00503fb0<Object016b23f8>(
            static_cast<Object016b23f8 *>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0))));
    canUseInfosSortedByAngle = 0;
    closeBodyRadius = 3.0f;
    apvLimitAngle = 90.0f;
    apvLimitRadiusMin = 2.4f;
    apvLimitRadiusMax = 9.5f;
    unknown1a4 = 0;
    unknown3a4 = 0;
    unknownd0 = 0;
    floorHightCount = 8;
    floorHightRadius = 1.0f;
    floorHeights.clear(0);
}

/* derived names: `target` made a copy of this: the ints and the points
 * copied; as many objects made (FUN_00cbc5a0 of the type at 0x5828c78 under
 * the empty name) as this holds when the counts differ, the old ones
 * dropped; then each reset and given this one's object's values (the records are Object016b23f8, "Ai2DistanceInformation").
 * In the constructor's file as in the base (between the constructor and FUN_00a83430, the appends after it):
 * with the append's body in sight, each new object's release reads the count through the address the raise
 * formed (`cmp dword [r13], 0xdeadc0de`) */
void Object016b2430::FUN_00a82fc0(Object016b2430 *target) const /* derived name */
{
    target->unknown24 = unknown24;
    target->unknown28 = unknown28;
    target->unknown30 = unknown30;
    target->unknown50 = unknown50;
    const unsigned count = record60.size();
    if (target->record60.size() != count) {
        target->record60.removeAll();
        for (unsigned i = 0; i < count; ++i)
            target->record60.push(Ref00503fb0<Object016b23f8>(
                static_cast<Object016b23f8 *>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0))));
    }
    for (unsigned i = 0; i < count; ++i) {
        target->record60.at(i)->reset();
        target->record60.at(i)->range = record60.at(i)->range;
        target->record60.at(i)->distance = record60.at(i)->distance;
        target->record60.at(i)->average = record60.at(i)->average;
        target->record60.at(i)->length = record60.at(i)->length;
        target->record60.at(i)->intLength = record60.at(i)->intLength;
        target->record60.at(i)->angle = record60.at(i)->angle;
        target->record60.at(i)->start = record60.at(i)->start;
        target->record60.at(i)->end = record60.at(i)->end;
        target->record60.at(i)->direction = record60.at(i)->direction;
        target->record60.at(i)->naviMeshRayLength = record60.at(i)->naviMeshRayLength;
        target->record60.at(i)->isHit = record60.at(i)->isHit;
        target->record60.at(i)->unknown94 = record60.at(i)->unknown94;
        target->record60.at(i)->isHitNaviMesh = record60.at(i)->isHitNaviMesh;
        target->record60.at(i)->unknown84 = record60.at(i)->unknown84;
        target->record60.at(i)->unknown88 = record60.at(i)->unknown88;
        target->record60.at(i)->unknowna0 = record60.at(i)->unknowna0;
    }
}

/* the appends over the distance records (FUN_00a83630, 14 call sites in FUN_00a7c0c0, FUN_00a7cc90, this
 * constructor, FUN_00a7eaa0 and FUN_00a82fc0) and over the rays (FUN_00a836f0, the two calls above): the typed
 * layer's push() (tlg_game_array01343a80.h), out of line, the instances of this file (the base places them right
 * after FUN_00a83430, where the file's instances fall) */
template void RefArray0134f620<Object016b23f8>::push(const Ref00503fb0<Object016b23f8> &);
template void RefArray0134f620<Object016b2430>::push(const Ref00503fb0<Object016b2430> &);
