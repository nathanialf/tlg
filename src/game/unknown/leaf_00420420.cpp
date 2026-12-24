/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axisangle.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a9838.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: one over a vector's length, zero where it is too short. The vector is read lane by
 * lane (0x420f4d: z is loaded behind the sum of the other two squares). In line at three sites
 * (0x4208e1 to 0x420923, 0x420afb to 0x420b41, 0x420f41 to 0x420f8c) */
static inline float inverseLength(const Float4A &v)
{
    const float squared = v.x * v.x + v.y * v.y + v.z * v.z;
    return squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(squared) : 0.0f;
}

/* derived name: a vector made one long, zero where it is too short. One function for the three
 * (inferred): the factor is the first operand at each (0x420926, 0x420ac1, 0x420b43, 0x420fd9) */
static inline Float4A unitOrZero(const Float4A &v)
{
    const float unit = inverseLength(v);
    return Float4A(unit * v.x, unit * v.y, unit * v.z, 0.0f);
}

/* derived name: a vector's three lanes times one factor (inferred: the three products stand together
 * ahead of the sums and differences at 0x420ced and 0x420ece) */
static inline Float4A scaled(const Float4A &v, float factor)
{
    return Float4A(v.x * factor, v.y * factor, v.z * factor, 0.0f);
}

/* derived name: a direction turned about an axis by an angle in degrees. The rotation is this
 * function's own (inferred): its slot stands above the slot of the direction it turns, made long
 * before it (rbp-0x40 at 0x420e91 and rbp-0x50 at 0x420b56), and where such turns repeat they share
 * one slot (FUN_00e88da0: rbp-0x70 at eight calls, 0xe8a028 to 0xe8d501; FUN_003e4230, whose
 * turnedAboutY() is the same about the y axis) */
static inline Float4A turnedAboutAxis(const Float4A &direction, const Float4A &axis, float angle)
{
    const Object00206a90 rotation(axis.x, axis.y, axis.z, angle);
    Float4A turned;
    FUN_01343bb0(&turned, direction, rotation.rotation);
    return turned;
}

/* FUN_00420420 (tlg_game_object016a9838.h): the names from +0x6c4 on, one part in +0x724 of them
 * and one more, while five more queries fit in the 64 (0x4212b0). For each node named: a query from
 * the point to its place at +0x120; where its first scale is over 0.3 four more, to the ends of
 * that scale across the way to it and across both. */
// NONMATCHING: 4,515 bytes for 4,499, 860 instructions for 860, 858 aligned (round 2460C). Open:
// y times the factor kept ahead of the scale's test (0x420926; with it 0x4208cb, 0x420ac1 and the
// registers of 0x4208c7 to 0x420a82). The 16 bytes are padding (14) and two longer encodings
// (0x420adf, 0x420ae3), no instruction.
int Object016a9838::FUN_00420420(const Float4A &from, const Float4A &look,
                                 Array05943280<Name> &names)
{
    if (unknown6c4 == 0)
        clearEntries();
    /* deleted through this pointer where no query was made (0x421442: the number times 0xb0 is what
     * is tested) */
    Member013455b0 *queries = new Member013455b0[64];
    /* the command holds them from the start (inferred: each store of a query's start makes the
     * query's address anew, 0x420a9a, 0x420cd9, 0x420eb2, 0x4210e0, 0x421244); the count is a local
     * without a sign (0x420923, 0x4212b6), where the command's is an int */
    Object016c70f8 command;
    command.entries = queries;
    /* the end of this part counted from its first name (0x420796, 0x4207a6), the queries made so far
     * (0x4207c5), then the index, the loop's own (0x4207c7). The tests stand in the order of
     * selectNext()'s loop, the room for five more behind them (inferred: 0x4212b0 to 0x4212c4 hold
     * the room, the end, the size, which this order gives) */
    const unsigned end = unknown6c4 + names.size() / unknown724 + 1;
    unsigned count = 0;
    for (unsigned i = unknown6c4; i < names.size() && i < end && count + 5 < 64; ++i) {
        ++unknown6c4;
        const Object016b85e0 *node = findNamed<Object016b85e0>(names.at(i), D_5939080);
        if (!node)
            continue;
        const Float4A &place = node->unknown120;
        const Float4A toward(place.x - from.x, place.y - from.y, place.z - from.z, 0.0f);
        const Float4A way = unitOrZero(toward);
        /* each query is emptied first; its name's number, its two ends and the raised count
         * follow (0x420a6a, 0x420a96, 0x420d2b, 0x4210ca: behind the release) */
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        command.entries[count].rotation10 = place;
        ++count;
        if (node->scale.x <= 0.3f)
            continue;
        const Float4A across(way.y * look.z - way.z * look.y, way.z * look.x - way.x * look.z,
                             way.x * look.y - way.y * look.x, 0.0f);
        const Float4A side = unitOrZero(across);
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        const Float4A sideReach = scaled(side, node->scale.x);
        command.entries[count].rotation10.set(sideReach.x + place.x, sideReach.y + place.y,
                                              sideReach.z + place.z, place.w);
        ++count;
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        const Float4A sideBack = scaled(side, node->scale.x);
        command.entries[count].rotation10.set(place.x - sideBack.x, place.y - sideBack.y,
                                              place.z - sideBack.z, place.w);
        ++count;
        const Float4A up = turnedAboutAxis(side, way, 90.0f);
        const Float4A rise = unitOrZero(up);
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        const Float4A riseReach = scaled(rise, node->scale.x);
        command.entries[count].rotation10.set(riseReach.x + place.x, riseReach.y + place.y,
                                              riseReach.z + place.z, place.w);
        ++count;
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        const Float4A riseBack = scaled(rise, node->scale.x);
        command.entries[count].rotation10.set(place.x - riseBack.x, place.y - riseBack.y,
                                              place.z - riseBack.z, place.w);
        ++count;
    }
    if (count != 0) {
        command.count = count;
        command.unknown24 = 4;
        D_5938c40->queue->push(&command, 1);
        entries.pushOwned(command);
    } else {
        delete[] queries;
    }
    if (unknown6c4 == names.size()) {
        unknown6c4 = 0;
        return 1;
    }
    return 0;
}
