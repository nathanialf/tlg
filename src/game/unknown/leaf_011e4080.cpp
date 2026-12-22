/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_object011e3df0.h"
#include "tlg_game_object016d6730.h"
#include "tlg_game_placeframe.h"

static const float D_14e2f80 = 0.5f;

/* derived name: how far a value is from low to high, 0 to 1. The same run
 * (the least of the value and high, less low, scaled by 1 / (high - low), 0
 * below low) stands at 0x44744e, 0x4a557e, 0x100f214 and 0x1457090. A helper
 * here: written out in the function, the unit stage multiplies `1 - part` out
 * (1386 bytes); the base keeps it, made once and used twice (0x11e4408,
 * 0x11e4593) */
static inline float partBetween(float value, float low, float high) /* derived name */
{
    return (clampTo(value, low, high) - low) / (high - low);
}

/* derived name: tlg_game_placeframe.h's place, the placed frame returned: the
 * first frame placed is made by it, neither by its default constructor (this
 * file holds no VECTOR_W) nor from a copy (frame60 is read as one 32-byte
 * vector, 0x11e40d5) */
static inline Frame016c1128 placedOn(const Frame016c1128 &under,
                                     const Frame016c1128 &local) /* derived name */
{
    Float4A offset;
    const Frame016c1128 parent(static_cast<const Float4Data &>(under.unknown0),
                               static_cast<const Float4Data &>(under.unknown10.xyzw));
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float x = parent.unknown0.x + offset.x;
    const float y = parent.unknown0.y + offset.y;
    const float z = parent.unknown0.z + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
    return Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                         static_cast<const Float4Data &>(placed.unknown10.xyzw));
}

/* FUN_011e4080: the first 26 keys placed one on the other by element 12 of
 * their lists, the lowest of them up to unknown150 kept; from how far that
 * hangs below the root and how far the record is, the height it is to be met
 * at, then the time its fall takes to that height and where it is by then */
void Member011cf340::FUN_011e4080(int limited)
{
    reachable = 1;
    outOfReach = 0;
    float lowest = frame160.unknown0.y + 30.0f;                    /* derived name */
    Frame016c1128 world = placedOn(frame60, lists28.at(0).at(12)); /* derived name */
    positions[0] = world.unknown0;
    lowest = world.unknown0.y < lowest ? world.unknown0.y : lowest;
    for (int i = 1; i < 26; ++i) {
        world = placedOn(world, lists28.at(i).at(12));
        positions[i] = world.unknown0;
        if (i <= unknown150)
            lowest = world.unknown0.y < lowest ? world.unknown0.y : lowest;
    }

    rise = 0.0f;
    const float hang = (frame160.unknown0.y - lowest) / length154; /* derived name */
    const float slack = partBetween(hang, 0.4f, 1.0f);             /* derived name */
    const float rest = 1.0f - slack;                               /* derived name */
    const float scale = unknown158;                        /* derived name; read once, 0x11e4394 */
    float height = (rest * 0.5f + slack * 3.85f) * scale;  /* derived name */
    const float reach = (length154 + length130) * 0.325f;  /* derived name */
    const Record011e3df0 *record = context->owner->record; /* derived name */
    const float x = record->position.x - frame160.unknown0.x; /* derived name */
    const float z = record->position.z - frame160.unknown0.z; /* derived name */
    float distance = sqrtf(x * x + z * z);                    /* derived name */
    if (distance > reach) {
        distance = reach;
        outOfReach = 1;
    }
    height *= clampTo(distance / reach, D_14e2f80, 1.0f);
    rise = height;
    const float top = height + lowest;                            /* derived name */
    const float above = top - context->owner->record->position.y; /* derived name */
    float time;                                                   /* derived name */
    if (above > 0.0f) {
        fallTime = 0.0f;
        time = 0.0f;
    } else {
        const float speed = context->owner->record->velocity.y;  /* derived name */
        const float square = speed * speed - 19.6f * above;      /* derived name */
        const float root = square < 0.0f ? 0.0f : sqrtf(square); /* derived name */
        const float first = (-speed - root) / -9.8f;             /* derived name */
        const float second = (root - speed) / -9.8f;             /* derived name */
        time = first > second ? first : second;
        fallTime = time;
        start = context->step->time + time;
        end = start;
    }
    if (limited && time < (rest * 0.8f + slack * (0.8f / 1.5f)) * scale)
        reachable = 0;
    const Record011e3df0 *falling = context->owner->record; /* derived name */
    landing = Float4(falling->position.x + falling->velocity.x * time, top,
                     falling->position.z + falling->velocity.z * time, falling->position.w);
}
