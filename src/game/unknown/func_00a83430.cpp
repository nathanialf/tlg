/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array01343a80.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b2430.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_object016b2468.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_unitdirection.h"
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

/* derived names: FUN_00a7c0c0 (three calls in FUN_00a7eaa0): the distance records filled from the members'
 * rays, one a ray: each ray's angle, length, direction and ends, its distance (`distances`, no more than
 * the hit's), the average with three neighbours on either side; then the records whose end does not
 * stand on the mesh marked (+0xa0) */
// NONMATCHING: in a module with this file and the callees' units, leaf_0134a810 among them, 3012 bytes for 3011,
// 426/644 (round 2854D). Left: the list in r15 behind the first walk in the base (0xa7ca82), in r12 here; the second
// walk's counter, record and list in r14, r15 and r12 in the base (0xa7cacd, 0xa7caf6, 0xa7caf3), in r15, r12 and r14
// here; the hit's first read by the object's address in the base (0xa7cbc5), by the hit's own here; the last length's
// registers (0xa7c642 to 0xa7c650)
void Object016b2430::FUN_00a7c0c0(const Member013455b0 *members, const float *distances,
                                  const Object016b2930 *holder)
{
    if (!members)
        return;
    unsigned count = record60.size();
    if (count != unknown28) {
        record60.removeAll();
        count = unknown28;
        for (unsigned i = 0; i < count; ++i)
            record60.push(
                Ref00503fb0<Object016b9108>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0)));
    }
    for (unsigned i = 0; i < count; ++i)
        record60.at(i)->reset();
    const float step = 360.0f / unknown28;
    for (unsigned i = 0; i < unknown28; ++i) {
        const Member013455b0 &member = members[i];
        const Float4A &from = member.rotation0;
        const float &fraction = member.record20.unknown10;
        float distance = distances[i];
        if (!(fraction < 0.0f) && !(fraction > 1.0f)) {
            const Holder0134af20 *held =
                static_cast<const Holder0134af20 *>(member.record20.unknown78.get());
            if (held && held->unknown30 != 0) {
                const float x = (member.rotation10.x - from.x) * fraction;
                const float y = (member.rotation10.y - from.y) * fraction;
                const float z = (member.rotation10.z - from.z) * fraction;
                const float hitLength = sqrtf(x * x + y * y + z * z);
                distance = distance < hitLength ? distance : hitLength;
            }
        }
        Object016b23f8 *record = record60.at(i);
        record->angle = i * step;
        const float x = member.rotation10.x - from.x;
        const float y = member.rotation10.y - from.y;
        const float z = member.rotation10.z - from.z;
        record->range = sqrtf(x * x + y * y + z * z);
        record->distance = distance;
        const Float4 along(member.rotation10.x - from.x, member.rotation10.y - from.y,
                           member.rotation10.z - from.z, member.rotation10.w);
        const float lengthSquared = along.x * along.x + along.y * along.y + along.z * along.z;
        const float scale =
            lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        const Float4 direction(along.x * scale, along.y * scale, along.z * scale, along.w);
        record->direction.set(direction.x, direction.y, direction.z, direction.w);
        record->start = from;
        record->end.set(direction.x * distance + from.x, direction.y * distance + from.y,
                        direction.z * distance + from.z, from.w);
        record->isHit =
            !(fraction < 0.0f) && !(fraction > 1.0f) && member.record20.unknown78.get() &&
            static_cast<const Holder0134af20 *>(member.record20.unknown78.get())->unknown30 != 0;
        const float hitX = (member.rotation10.x - from.x) * fraction;
        const float hitY = (member.rotation10.y - from.y) * fraction;
        const float hitZ = (member.rotation10.z - from.z) * fraction;
        record->unknown94 = sqrtf(hitX * hitX + hitY * hitY + hitZ * hitZ);
        record->isHitNaviMesh = distance < unknown24;
        record->naviMeshRayLength = distances[i];
        record->unknown84 = 0;
        record->unknown88 = 0;
    }
    for (int i = 0; i < (int)unknown28; ++i) {
        Object016b23f8 *record = record60.at(i);
        float sum = record->distance;
        int next = i;
        int previous = i;
        for (int k = 0; k < 3; ++k) {
            next = (next + 1) % unknown28;
            previous = (previous > 0 ? previous : unknown28) - 1;
            sum += record60.at(next)->distance;
            sum += record60.at(previous)->distance;
            record->unknown84 += record60.at(next)->isHit == 1;
            record->unknown88 += record60.at(previous)->isHit == 1;
        }
        record->average = sum / 7.0f;
        record->length = std::min(record->average, record->distance);
        const int hundredths = (int)(record->length * 100.0f);
        record->intLength = hundredths % 10 >= 5 ? hundredths / 10 * 10 + 10 : hundredths / 10 * 10;
    }
    const Object016b2388 *approach = holder->approachData128.get();
    if (approach) {
        const float halfAngle = approach->centerAngle * 0.5f;
        const Object016b85e0 *owner =
            static_cast<const Links00aabe40 *>(holder->interestSystem.get())
                ->unknown28.get()
                ->node28.get();
        if (halfAngle < 180.0f) {
            const Float4A dir = approach->dir;
            for (int i = 0; i < (int)unknown28; ++i) {
                Object016b23f8 *record = record60.at(i);
                const float cosine = dir.x * record->direction.x + dir.y * record->direction.y +
                                     dir.z * record->direction.z;
                if (acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f >
                    halfAngle) {
                    bool isOutside = true;
                    for (unsigned j = 0; j < approach->localDirs.size(); ++j) {
                        Float4A direction;
                        FUN_01343bb0(&direction,
                                     reinterpret_cast<const Float4A &>(approach->localDirs.at(j)),
                                     reinterpret_cast<const Float4A &>(owner->unknown140));
                        const float lengthSquared = direction.x * direction.x +
                                                    direction.y * direction.y +
                                                    direction.z * direction.z;
                        const float scale = lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f
                                                ? 1.0f / sqrtf(lengthSquared)
                                                : 0.0f;
                        const Float4 products(direction.x * record->direction.x,
                                              direction.y * record->direction.y,
                                              direction.z * record->direction.z, direction.w);
                        const float turned = (products.x + products.y + products.z) * scale;
                        if (acosf(turned < -1.0f ? -1.0f : (turned < 1.0f ? turned : 1.0f)) *
                                57.29578f <=
                            halfAngle) {
                            isOutside = false;
                            break;
                        }
                    }
                    if (isOutside)
                        record->unknowna0 = 1;
                }
            }
        }
    }
    Mesh00912740 *mesh = holder->navmesh.get();
    if (!mesh)
        return;
    const float height = unknown50.y;
    for (int i = 0; i < (int)unknown28; ++i) {
        Object016b23f8 *record = record60.at(i);
        if (record->unknowna0)
            continue;
        const Float4 along(record->direction.x * record->length,
                           record->direction.y * record->length,
                           record->direction.z * record->length, record->direction.w);
        const float x = along.x + record->start.x;
        const float y = along.y + record->start.y;
        const float z = along.z + record->start.z;
        memberf0.unknown10.set(x, y, z, record->start.w);
        memberf0.unknown20.set(0.05f, 6.0f, 0.05f, 1.0f);
        memberf0.startAgain();
        FUN_00912740(mesh, &memberf0);
        if (memberf0.unknown44 != 1 ||
            std::max(x, memberf0.hit.x) - std::min(x, memberf0.hit.x) > 0.01f ||
            std::max(z, memberf0.hit.z) - std::min(z, memberf0.hit.z) > 0.01f ||
            std::max(memberf0.hit.y, height) - std::min(memberf0.hit.y, height) >= 4.0f)
            record->unknowna0 = 1;
    }
}

/* derived name: which of the first `count` records has its ray nearest the direction to `point` on the ground. In line
 * in FUN_00a7cc90, its only caller: the length's vector shares its slot with the rotation (rbp-0x40 at 0xa7cde2 and
 * 0xa7ce76), and the turned direction (rbp-0x70 at 0xa7cee3) stands behind the quotient and the zero (rbp-0x50 at
 * 0xa7ce2f, rbp-0x60 at 0xa7ce44) and ahead of the caller's two arrays (rbp-0x90 at 0xa7cccc, rbp-0xb0 at 0xa7cd02) */
int nearestRecord(const RefArray0134f620<Object016b23f8> &records, int count, const Float4A &axis,
                  const Float4A &ray, const Float4A &center, const Float4 &point) /* derived name */
{
    const Float4A flat(point.x - center.x, 0.0f, point.z - center.z, point.w);
    const Float4A toward = normalized(flat);
    float best = 360.0f;
    int nearest = 0;
    for (int i = 0; i < count; ++i) {
        Object00206a90 rotation;
        FUN_00206950(&rotation, axis.x, axis.y, axis.z, records.at(i)->angle);
        const float cosine = dot(unitDirection(turnedPoint(ray, rotation.rotation)), toward);
        const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
        if (best > angle) {
            best = angle;
            nearest = i;
        }
    }
    return nearest;
}

/* derived names: FUN_00a7cc90: of the records at +0x60 (Ai2DistanceInformation,
 * one per ray), the one whose ray (the vector at +0x40 turned about the axis
 * at +0x30 by the record's angle) makes the least angle with the direction
 * from the point at +0x50 to `point` on the ground; from it the records
 * half the divide count ahead of it and behind it (modulo the count at
 * +0x28), those past half a turn (or one step) dropped from both lists, and
 * their distances appended to `right` and `left`. 0 with no records, else 1. */
// NONMATCHING: 40/579, 2028 bytes for 2543, in a module with this file and the callees' units (round 2854D). The
// step is worked out ahead of the search (+0x28 read at 0xa7cd6e, converted at 0xa7ce6c) and divided behind it, ahead
// of the second loop (0xa7cfc8), where the limit reads it; the dropping loop runs only where the first list holds something
// (0xa7d03d, 0xa7d040: past the right list's loop; the way out at 0xa7d057 enters that loop without a test) and
// compares the limit with the product, the limit first (0xa7d0b1, 0xa7d0b5). Left:
// the two local arrays' destructors, in line in the base (0xa7d453 to 0xa7d651) and called here (0x134f620); `left` in
// its slot from the entry in the base (0xa7ccaf), in r15 here; the point's w read ahead of +0x28 in the base (0xa7cd68,
// 0xa7cd6e), behind it here; the first list in rbx in the dropping loop in the base (0xa7d06c), in rsi here.
int Object016b2430::FUN_00a7cc90(const Float4 *point, Array01343a80<float> *right,
                                 Array01343a80<float> *left)
{
    RefArray0134f620<Object016b23f8> ahead;
    RefArray0134f620<Object016b23f8> behind;
    const int count = record60.size();
    if (count <= 0)
        return 0;
    const float step = 360.0f / unknown28;
    const int nearest = nearestRecord(record60, count, unknown30, unknown40, unknown50, *point);
    const float limit = step > 180.0f ? step : 180.0f;
    const unsigned half = unknown28 / 2;
    for (unsigned i = 0; i <= half; ++i) {
        const int next = (nearest + i) % unknown28;
        const int previous = (nearest - i + unknown28) % unknown28;
        ahead.push(record60.slot(next));
        behind.push(record60.slot(previous));
    }
    if (ahead.size() > 0) {
        for (int i = ahead.size() - 1; i >= 0; --i) {
            if (limit < (float)i * step) {
                ahead.removeAt(i);
                behind.removeAt(i);
            }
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
    Ref00503fb0<Object016b9108> ray;
    for (int i = 0; i < 4; ++i) {
        ray.set(FUN_00cbc5a0(D_5945a38, D_5828c80, Name(), 0));
        static_cast<Object016b2430 *>(ray.get())->record60.removeAll();
        for (unsigned j = 0; j < divide; ++j)
            static_cast<Object016b2430 *>(ray.get())->record60.push(
                Ref00503fb0<Object016b9108>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0)));
        references78.push(ray);
        ray.set(FUN_00cbc5a0(D_5945a38, D_5828c80, Name(), 0));
        static_cast<Object016b2430 *>(ray.get())->record60.removeAll();
        for (unsigned j = 0; j < divide; ++j)
            static_cast<Object016b2430 *>(ray.get())->record60.push(
                Ref00503fb0<Object016b9108>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0)));
        references90.push(ray);
    }
    references138.Object0134f620::clear(0);
    for (unsigned j = 0; j < divide; ++j)
        references138.push(
            Ref00503fb0<Object016b9108>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0)));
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
            target->record60.push(
                Ref00503fb0<Object016b9108>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0)));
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
template void RefArray0134f620<Object016b23f8>::push(const Ref00503fb0<Object016b9108> &);
template void RefArray0134f620<Object016b2430>::push(const Ref00503fb0<Object016b9108> &);
