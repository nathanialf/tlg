/* src/include/tlg_game_pointingcamparam.h: the values a character's joints
 * are moved and turned by toward the pointing camera (game region;
 * docs/TARGETS.md). */
#ifndef TLG_GAME_POINTINGCAMPARAM_H
#define TLG_GAME_POINTINGCAMPARAM_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* The executable registers "ValueAtPoint" (FUN_009c42e0 at 0x9c6f83: 0x50
 * bytes): "enable", "pos" and "value". FUN_0100e3e0 passes over a point that
 * is not enabled (0x100e637). */
class ValueAtPoint : public Object016b9108
{
  public:
    int enable;    /* +0x24 */
    Float4A pos;   /* +0x30 */
    Float4A value; /* +0x40 */
};

/* The executable registers "PointingCamParam" (FUN_009c42e0 at 0x9c778b:
 * 0x60 bytes): "addRotations" and "addPositions", each of "ValueAtPoint",
 * and "interpolationFactor", the power of the distance a point's value is
 * weighted by (0x100e5d3). */
class PointingCamParam : public Object016b9108
{
  public:
    Array05943280<Ref00503fb0<ValueAtPoint>> addRotations; /* +0x28 */
    Array05943280<Ref00503fb0<ValueAtPoint>> addPositions; /* +0x40 */
    float interpolationFactor;                             /* +0x58 */
};

static_assert(sizeof(ValueAtPoint) == 0x50, "ValueAtPoint: the size registered");
static_assert(sizeof(PointingCamParam) == 0x60, "PointingCamParam: the size registered");

#endif
