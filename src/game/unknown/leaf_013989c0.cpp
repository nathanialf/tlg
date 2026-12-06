/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ranges013989c0.h"

// NONMATCHING: 118/142 at the base's 745 bytes: every instruction the base's but the spill
// slots of each point's four values (the base's frame holds low.x, low.y, extent.y, extent.x,
// the first draw from the top; here low.y, extent.y, low.x, extent.x): the order the register
// allocator spills them in (StackSlotColoring keeps the slots' own order at equal weights).
// The SLP pairing of rounds before is gone with the point's own copy constructor (round 905S,
// tlg_game_ranges013989c0.h).
void FUN_013989c0(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[0] = 0.0f;
    draw->origin[1] = 0.0f;
    draw->origin[2] = 0.0f;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
    draw->points[2] = randomIn013989c0(ranges->third);
    draw->points[3] = randomIn013989c0(ranges->fourth);
}

// NONMATCHING: as FUN_013989c0 (the spill slots' order; the base's size and instructions)
void FUN_01398cb0(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[0] =
        randomIn013989c0(ranges->pitchCentre, ranges->pitchExtent) * DEGREES_TO_RADIANS;
    const int side = rand();
    const float yaw = randomIn013989c0(ranges->yawCentre, ranges->yawExtent) * DEGREES_TO_RADIANS;
    draw->origin[1] = (side & 1) ? yaw : -yaw;
    draw->origin[2] = 0.0f;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
    draw->points[2] = randomIn013989c0(ranges->third);
    draw->points[3] = randomIn013989c0(ranges->fourth);
}

// NONMATCHING: as FUN_013989c0 (the spill slots' order; the base's size and instructions)
void FUN_01399060(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[2] = randomBetween013989c0(ranges->rollLow, ranges->rollHigh) * DEGREES_TO_RADIANS;
    draw->origin[0] = 0.0f;
    draw->origin[1] = 0.0f;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
    draw->points[2] = randomIn013989c0(ranges->third);
    draw->points[3] = randomIn013989c0(ranges->fourth);
}

// NONMATCHING: as FUN_013989c0 (the spill slots' order; the base's size and instructions)
void FUN_013995d0(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[0] =
        randomIn013989c0(ranges->pitchCentre, ranges->pitchExtent) * DEGREES_TO_RADIANS;
    const int side = rand();
    const float yaw = randomIn013989c0(ranges->yawCentre, ranges->yawExtent) * DEGREES_TO_RADIANS;
    draw->origin[1] = (side & 1) ? yaw : -yaw;
    draw->origin[2] = randomBetween013989c0(ranges->rollLow, ranges->rollHigh) * DEGREES_TO_RADIANS;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
}
