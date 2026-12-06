/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ranges013989c0.h"

/* derived name: two pi times the frequency of a period, zero for none */
static inline float rateOf0139a520(float period)
{
    const float frequency = fabsf(period) > 0.00001f ? 1.0f / period : 0.0f;
    return frequency * (2.0f * 3.14159265f);
}

// NONMATCHING: 85/113 at the base's 570 bytes: every instruction the base's but the frame
// (0x40 against 0x30): the spill slots' order, as FUN_013989c0 (the base's two 16-byte slots
// of the period are the first two; here the second's is the third)
/* derived name: the draw of FUN_013989c0, then a fifth point, a period from
 * the sixth range, a point between zero and the period and the period's
 * rate */
void FUN_0139a520(const Ranges013989c0 *ranges, Draw013989c0 *draw) /* derived name */
{
    FUN_013989c0(ranges, draw);
    draw->point2c = randomIn013989c0(ranges->fifth);
    const Vector2013989c0 period = randomIn013989c0(ranges->sixth);
    const float x = randomUnit013989c0();
    const float y = randomUnit013989c0();
    draw->point34 = Vector2013989c0(x * period.x, y * period.y);
    draw->rate3c = Vector2013989c0(rateOf0139a520(period.x), rateOf0139a520(period.y));
}

// NONMATCHING: 85/113 at the base's 570 bytes: as FUN_0139a520 above, the frame (0x40 against 0x30)
/* derived name: FUN_0139a520 over the draw of FUN_01398cb0 (mode 1 of FUN_0139a270) */
void FUN_0139a760(const Ranges013989c0 *ranges, Draw013989c0 *draw) /* derived name */
{
    FUN_01398cb0(ranges, draw);
    draw->point2c = randomIn013989c0(ranges->fifth);
    const Vector2013989c0 period = randomIn013989c0(ranges->sixth);
    const float x = randomUnit013989c0();
    const float y = randomUnit013989c0();
    draw->point34 = Vector2013989c0(x * period.x, y * period.y);
    draw->rate3c = Vector2013989c0(rateOf0139a520(period.x), rateOf0139a520(period.y));
}

// NONMATCHING: as FUN_0139a760 (the frame)
/* derived name: FUN_0139a520 over the draw of FUN_01399060 (mode 2 of FUN_0139a270) */
void FUN_0139a9a0(const Ranges013989c0 *ranges, Draw013989c0 *draw) /* derived name */
{
    FUN_01399060(ranges, draw);
    draw->point2c = randomIn013989c0(ranges->fifth);
    const Vector2013989c0 period = randomIn013989c0(ranges->sixth);
    const float x = randomUnit013989c0();
    const float y = randomUnit013989c0();
    draw->point34 = Vector2013989c0(x * period.x, y * period.y);
    draw->rate3c = Vector2013989c0(rateOf0139a520(period.x), rateOf0139a520(period.y));
}
