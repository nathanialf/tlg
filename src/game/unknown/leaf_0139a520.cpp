/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"
#include "tlg_game_ranges013989c0.h"

/* derived name: two pi times the frequency of a period, zero for none */
static inline float rateOf0139a520(float period)
{
    const float frequency = fabsf(period) > 0.00001f ? 1.0f / period : 0.0f;
    return frequency * (2.0f * 3.14159265f);
}

/* derived name: the draw of FUN_013989c0, then a fifth point, a period from
 * the sixth range, a point between zero and the period and the period's
 * rate */
void FUN_0139a520(const Object016cfb98 *object, Entry016cfb98 *entry) /* derived name */
{
    const Ranges013989c0 *ranges = reinterpret_cast<const Ranges013989c0 *>(object);
    Draw013989c0 *draw = reinterpret_cast<Draw013989c0 *>(entry);
    FUN_013989c0(ranges, draw);
    draw->point2c = randomIn013989c0(ranges->fifth);
    const Vector2013989c0 period = randomIn013989c0(ranges->sixth);
    const float x = randomUnit013989c0();
    const float y = randomUnit013989c0();
    draw->point34 = Vector2013989c0(x * period.x, y * period.y);
    draw->rate3c = Vector2013989c0(rateOf0139a520(period.x), rateOf0139a520(period.y));
}

/* derived name: FUN_0139a520 over the draw of FUN_01398cb0 (mode 1 of FUN_0139a270) */
void FUN_0139a760(const Object016cfb98 *object, Entry016cfb98 *entry) /* derived name */
{
    const Ranges013989c0 *ranges = reinterpret_cast<const Ranges013989c0 *>(object);
    Draw013989c0 *draw = reinterpret_cast<Draw013989c0 *>(entry);
    FUN_01398cb0(ranges, draw);
    draw->point2c = randomIn013989c0(ranges->fifth);
    const Vector2013989c0 period = randomIn013989c0(ranges->sixth);
    const float x = randomUnit013989c0();
    const float y = randomUnit013989c0();
    draw->point34 = Vector2013989c0(x * period.x, y * period.y);
    draw->rate3c = Vector2013989c0(rateOf0139a520(period.x), rateOf0139a520(period.y));
}

/* derived name: FUN_0139a520 over the draw of FUN_01399060 (mode 2 of FUN_0139a270) */
void FUN_0139a9a0(const Object016cfb98 *object, Entry016cfb98 *entry) /* derived name */
{
    const Ranges013989c0 *ranges = reinterpret_cast<const Ranges013989c0 *>(object);
    Draw013989c0 *draw = reinterpret_cast<Draw013989c0 *>(entry);
    FUN_01399060(ranges, draw);
    draw->point2c = randomIn013989c0(ranges->fifth);
    const Vector2013989c0 period = randomIn013989c0(ranges->sixth);
    const float x = randomUnit013989c0();
    const float y = randomUnit013989c0();
    draw->point34 = Vector2013989c0(x * period.x, y * period.y);
    draw->rate3c = Vector2013989c0(rateOf0139a520(period.x), rateOf0139a520(period.y));
}

/* derived name: every entry the other variant's list of each record names,
 * from the record's start on, given to the draw. In a unit other than
 * scatter()'s: the base's thunk 0x1397c00 holds scatter() with the four
 * loops, more than a call site admits once they are in it, so they went in at
 * the link; no copy is left in the executable */
void Object016cfb98::scatterEach(Draw draw)
{
    Entry016cfb98 *source = table->source;
    if (!source)
        return;
    const unsigned count = records->records.size();
    for (unsigned i = 0; i < count; ++i) {
        const Record016cf9f8 &record = records->records.at(i);
        const Array05943280<unsigned> &list = record.list(records->variant ^ 1);
        const unsigned *indices = list.begin();
        const unsigned size = list.size();
        for (unsigned n = record.cursor.start; n < size; ++n)
            draw(this, &source[indices[n]]);
    }
}
