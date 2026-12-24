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

/* derived name: a query emptied and given its name's place and its start, in line at five sites
 * (0x420940 to 0x420a9a, 0x420b74 to 0x420cd9, 0x420d3e to 0x420eb2, 0x420fa3 to 0x4210e0,
 * 0x421132 to 0x421244) */
static inline Member013455b0 &startQuery(Member013455b0 &query, unsigned index, const Float4A &from)
{
    query.reset();
    query.unknowna0 = reinterpret_cast<void *>(static_cast<u64>(index));
    query.rotation0 = from;
    return query;
}

/* FUN_00420420 (tlg_game_object016a9838.h): the names from +0x6c4 on, one part in +0x724 of them
 * and one more, while five more queries fit in the 64 (0x4212b0). For each node named: a query from
 * the point to its place at +0x120; where its first scale is over 0.3 four more, to the ends of
 * that scale across the way to it and across both. */
// NONMATCHING: 4,533 bytes for 4,499, 863 instructions for 860, 765 aligned (round 2450C). Open: the test for
// five more queries stands ahead of the index and its end in the base (0x4212b0), behind them here;
// the index is kept in 32 bits there (0x4207f0); the vector across is stored once (0x420b56), twice
// here; the null arm of the block of the entries (0x421401 to 0x421410).
int Object016a9838::FUN_00420420(const Float4A &from, const Float4A &look,
                                 Array05943280<Name> &names)
{
    if (unknown6c4 == 0)
        clearEntries();
    Member013455b0 *queries = new Member013455b0[64];
    unsigned count = 0;
    const unsigned end = unknown6c4 + names.size() / unknown724 + 1;
    for (unsigned i = unknown6c4; count + 5 < 64 && i < end && i < names.size(); ++i) {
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
        startQuery(queries[count++], i, from).rotation10 = place;
        if (node->scale.x <= 0.3f)
            continue;
        Float4A side(way.y * look.z - way.z * look.y, way.z * look.x - way.x * look.z,
                     way.x * look.y - way.y * look.x, 0.0f);
        const float sideUnit = inverseLength(side.x, side.y, side.z);
        side.set(side.x * sideUnit, side.y * sideUnit, side.z * sideUnit, 0.0f);
        startQuery(queries[count++], i, from)
            .rotation10.set(side.x * node->scale.x + place.x, side.y * node->scale.x + place.y,
                            side.z * node->scale.x + place.z, place.w);
        startQuery(queries[count++], i, from)
            .rotation10.set(place.x - side.x * node->scale.x, place.y - side.y * node->scale.x,
                            place.z - side.z * node->scale.x, place.w);
        Object00206a90 quarter(way.x, way.y, way.z, 90.0f);
        Float4A up;
        FUN_01343bb0(&up, side, quarter.rotation);
        const float upUnit = inverseLength(up.x, up.y, up.z);
        const Float4 rise(up.x * upUnit, up.y * upUnit, up.z * upUnit, 0.0f);
        startQuery(queries[count++], i, from)
            .rotation10.set(rise.x * node->scale.x + place.x, rise.y * node->scale.x + place.y,
                            rise.z * node->scale.x + place.z, place.w);
        startQuery(queries[count++], i, from)
            .rotation10.set(place.x - rise.x * node->scale.x, place.y - rise.y * node->scale.x,
                            place.z - rise.z * node->scale.x, place.w);
    }
    if (count != 0) {
        Object016c70f8 command;
        command.entries = queries;
        command.count = count;
        command.unknown24 = 4;
        D_5938c40->queue->push(&command, 1);
        entries.push(command);
    } else {
        delete[] queries;
    }
    if (unknown6c4 == names.size()) {
        unknown6c4 = 0;
        return 1;
    }
    return 0;
}
