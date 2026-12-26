/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00774560.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_point007560c0.h"

/* derived name, not traced (as leaf_00799560.cpp declares it) */
void FUN_00755d60(Part00799560 *part, TrackerC00799560 *tracker, int index,
                  PathPoint00b0bbf0 *record, const Float4A &offset, const Float4A &turn,
                  const Float4A &point, const Float4A &offset2); /* derived name */

const Float4 &nearer(const Float4 &a, const Float4 &b, const Float4 &c) /* derived name */
{
    return distance(b, c.x, c.y, c.z) > distance(a, c.x, c.y, c.z) ? a : b;
}

void between(Float4 *out, const Float4 &a, const Float4 &b, float t) /* derived name */
{
    out->x = (b.x - a.x) * t + a.x;
    out->y = (b.y - a.y) * t + a.y;
    out->z = (b.z - a.z) * t + a.z;
    out->w = a.w;
}

/* derived names: each record of the part is handed to FUN_00755d60 with the
 * place on it that answers the origin: where the stretch between its two
 * ends crosses the plane through the origin that the record's normal stands
 * on (the middle when the two ends lie level with it), or whichever end is
 * the nearer when both lie on one side; a record whose place is farther from
 * the origin than the limit, or not nearer than what the tracker holds, is
 * passed over. The two ends and the normal are taken out of the record
 * before anything is asked of them (0x75613f, 0x756144: each end read whole,
 * every later use a lane of the copy; 0x75612d to 0x756139: the normal's
 * three lanes, each then made a pair where it was read, 0x756156 to
 * 0x756160). Each end's side of the plane is the normal's product with the
 * end, lane by lane, and then the three lanes' sum (0x756184 to 0x75619e:
 * the three products of the two ends, ahead of both sums at 0x7561a2 and
 * 0x7561a6; leaf_00ff5c30.cpp has the same figure in a row). The crossing is
 * asked first and the two ends' distances second (0x7561be, 0x7561c2): the
 * end b's arm is the last thing ahead of the limit's test, so its distance
 * is carried over before its end is stored (0x756330, 0x756334), where the
 * end a's arm stores and leaves (0x756234, 0x756239). The part and the
 * tracker are taken by reference, as leaf_00799560.cpp holds them: what the
 * tracker holds is read ahead of its own test, apart from the compare
 * (0x756340, 0x756347) */
// NONMATCHING: 748 of 748 bytes, 175 of 175 instructions, 171 alike as last measured (p92a, this text's code): b's y and z hold xmm9 and xmm8 where the base holds xmm8 and xmm9 (0x756248, 0x75624c, read at 0x756296, 0x75629a); nothing else differs
void FUN_007560c0(Part00799560 &part, TrackerC00799560 &tracker, const Float4A &turn,
                  const Float4A &point, const Float4A &origin, float limit) /* derived name */
{
    for (unsigned i = 0; i < part.records.size(); ++i) {
        PathPoint00b0bbf0 &record = part.records.at(i);
        const Float4 a = record.position;
        const Float4 b = record.end;
        const Float4 normal = record.normal;
        const float height = normal.x * origin.x + normal.y * origin.y + normal.z * origin.z;
        const Float4 productA(normal.x * a.x, normal.y * a.y, normal.z * a.z, 0.0f);
        const float sideA = productA.x + productA.y + productA.z - height;
        const Float4 productB(normal.x * b.x, normal.y * b.y, normal.z * b.z, 0.0f);
        const float sideB = productB.x + productB.y + productB.z - height;
        Float4A place;
        float away;
        if (sideB * sideA <= 0.0f) {
            float t = 0.5f;
            if (absolute(sideB - sideA) > 1e-5f) {
                t = -sideA / (sideB - sideA);
                t = t < 0.0f ? 0.0f : (t < 1.0f ? t : 1.0f);
            }
            between(&place.unaligned(), a, b, t);
            away = distance(place.unaligned(), origin.x, origin.y, origin.z);
        } else {
            const float distanceA = distance(a, origin.x, origin.y, origin.z);
            const float distanceB = distance(b, origin.x, origin.y, origin.z);
            if (distanceA < distanceB) {
                away = distanceA;
                place = a;
            } else {
                away = distanceB;
                place = b;
            }
        }
        if (away > limit)
            continue;
        if (tracker.values.unknown34 > away)
            FUN_00755d60(&part, &tracker, i, &record, place, turn, point, origin);
    }
}
