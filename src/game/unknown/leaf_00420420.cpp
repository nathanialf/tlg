/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axisangle.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a9838.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: one over a vector's length, zero where it is too short; in line at three sites
 * (0x4208e1 to 0x420923, 0x420afb to 0x420b41, 0x420f41 to 0x420f8c) */
static inline float inverseLength(float x, float y, float z)
{
    const float squared = x * x + y * y + z * z;
    return squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(squared) : 0.0f;
}

/* FUN_00420420 (tlg_game_object016a9838.h): the names from +0x6c4 on, one part in +0x724 of them
 * and one more, while five more queries fit in the 64 (0x4212b0). For each node named: a query from
 * the point to its place at +0x120; where its first scale is over 0.3 four more, to the ends of
 * that scale across the way to it and across both. */
// NONMATCHING: 4,515 bytes for 4,499, 860 instructions for 860, 854 aligned (round 2454C). Open:
// places alone: the zero of the count (0x4207c5); y times the length made ahead of the first query
// (0x420926; with it 0x4208cb and 0x420ac1); query 3 along x and the load of y (0x420ed2 to
// 0x420ede); the load of up.z (0x420f41); 16 bytes of size, not read.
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
    /* the first name of this part, the end counted from it, then the queries made so far (0x420796,
     * 0x4207a6, 0x4207c5) */
    unsigned i = unknown6c4;
    const unsigned end = i + names.size() / unknown724 + 1;
    unsigned count = 0;
    for (; count + 5 < 64 && i < end && i < names.size(); ++i) {
        ++unknown6c4;
        const Object016b85e0 *node = findNamed<Object016b85e0>(names.at(i), D_5939080);
        if (!node)
            continue;
        const Float4A &place = node->unknown120;
        const float x = place.x - from.x;
        const float y = place.y - from.y;
        const float z = place.z - from.z;
        const float unit = inverseLength(x, y, z);
        const Float4 way(x * unit, y * unit, z * unit, 0.0f);
        /* each query is emptied first; its name's number, its two ends and the raised count
         * follow (0x420a6a, 0x420a96, 0x420d2b, 0x4210ca: behind the release) */
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        command.entries[count].rotation10 = place;
        ++count;
        if (node->scale.x <= 0.3f)
            continue;
        const float acrossX = way.y * look.z - way.z * look.y;
        const float acrossY = way.z * look.x - way.x * look.z;
        const float acrossZ = way.x * look.y - way.y * look.x;
        const float sideUnit = inverseLength(acrossX, acrossY, acrossZ);
        const Float4A side(acrossX * sideUnit, acrossY * sideUnit, acrossZ * sideUnit, 0.0f);
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        command.entries[count].rotation10.set(side.x * node->scale.x + place.x,
                                              side.y * node->scale.x + place.y,
                                              side.z * node->scale.x + place.z, place.w);
        ++count;
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        command.entries[count].rotation10.set(place.x - side.x * node->scale.x,
                                              place.y - side.y * node->scale.x,
                                              place.z - side.z * node->scale.x, place.w);
        ++count;
        Object00206a90 quarter(way.x, way.y, way.z, 90.0f);
        Float4A up;
        FUN_01343bb0(&up, side, quarter.rotation);
        const float upUnit = inverseLength(up.x, up.y, up.z);
        const Float4 rise(up.x * upUnit, up.y * upUnit, up.z * upUnit, 0.0f);
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        command.entries[count].rotation10.set(rise.x * node->scale.x + place.x,
                                              rise.y * node->scale.x + place.y,
                                              rise.z * node->scale.x + place.z, place.w);
        ++count;
        command.entries[count].reset();
        command.entries[count].unknowna0 = reinterpret_cast<void *>(static_cast<u64>(i));
        command.entries[count].rotation0 = from;
        command.entries[count].rotation10.set(place.x - rise.x * node->scale.x,
                                              place.y - rise.y * node->scale.x,
                                              place.z - rise.z * node->scale.x, place.w);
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
