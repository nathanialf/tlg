/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ranges013989c0.h"

void FUN_013989c0(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[0] = FLOAT3_ZERO.x;
    draw->origin[1] = FLOAT3_ZERO.y;
    draw->origin[2] = FLOAT3_ZERO.z;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
    draw->points[2] = randomIn013989c0(ranges->third);
    draw->points[3] = randomIn013989c0(ranges->fourth);
}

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
