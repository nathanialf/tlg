/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object01367690.h"
#include "tlg_game_record0136ad80.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: where a walk along the edge starts (0x7a52d7, 0x7a5979) */
static inline const Float4A &startOf(const PathPoint00b0bbf0 &edge, int forward)
{
    return forward ? edge.position : edge.end;
}

/* derived name: x, y and z turned round, w kept: a direction the other way (0x7a5470 to 0x7a549b,
 * 0x7a5500 to 0x7a5551) and a rotation undone (0x7a5591 to 0x7a55ac, 0x7a5662, 0x7a5738) */
static inline Float4A reversed(const Float4 &v)
{
    return Float4A(-v.x, -v.y, -v.z, v.w);
}

/* derived name: the way a walk along the edge goes (0x7a5438 to 0x7a54ab, 0x7a54b1 to 0x7a5559,
 * 0x7a598e to 0x7a59c0) */
static inline Float4A wayOf(const PathPoint00b0bbf0 &edge, int forward)
{
    return forward ? Float4A(edge.side) : reversed(edge.side);
}

/* derived name: what makes a length one, from its square; 0 when too short (0x7a55de to 0x7a5618,
 * 0x7a56ab to 0x7a56dd, 0x7a5797 to 0x7a57c9, 0x7a580d to 0x7a582b) */
static inline float unitScale(float lengthSquared)
{
    const float epsilon = 1e-5f;
    return lengthSquared - epsilon * epsilon > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
}

/* derived name: a way along the edges walked from the record's point: over the record's distance
 * from edge to edge by their links, each edge asked for the record's flags and, where the record
 * says so, for the angle between the two ways within its bounds. The answer: 1 the way was walked
 * whole, 2 no further edge, 3 an edge without the flags, 4 an angle out of bounds; the edge, the
 * sense it is walked in, how far along it and the point there */
// NONMATCHING: 2,111 of 2,088 bytes, 340 of 415 instructions alike with registers masked (a mini, round 2672S): an
// edge's end is one 16-byte load here, two quadwords in the base (0x7a5395, 0x7a5398) whose halves are parted where
// they are stored (0x7a5a48); the two tests of the angle leave through a flag here, by two jumps in the base
// (0x7a591b, 0x7a5926); whether the edge is walked forward is kept as a flag of its own here, tested again in the base
// (0x7a5389)
void FUN_007a5270(const Edges007a5270 *way, Record0136ad80 *record)
{
    int index = record->edge;
    int forward = record->unknown4;
    const Float4 from(record->target);
    const Float4A &start = startOf(way->edges[index], forward);
    const float dx = from.x - start.x;
    const float dy = from.y - start.y;
    const float dz = from.z - start.z;
    float along = sqrtf(dx * dx + dy * dy + dz * dz);
    int answer = 1;
    Float4 place;
    const float distance = fabsf(record->unknownc);
    if (distance > 1e-5f) {
        along = distance + along;
        const u32 mask = record->id; /* read once (0x7a5363) */
        for (;;) {
            const PathPoint00b0bbf0 &edge = way->edges[index];
            const float length = edge.length;
            if (along <= length) {
                const Float4A from =
                    startOf(edge, forward); /* read whole first (0x7a597d to 0x7a598b) */
                const Float4A ahead = wayOf(edge, forward);
                /* three products, then three sums (0x7a59d7 to 0x7a59eb) */
                place = from + along * Vector0077bac0(ahead);
                answer = 1;
                break;
            }
            /* the far end read whole (0x7a5395, 0x7a5398), its lanes parted where they are stored
             * (0x7a5a48) */
            place = Vector4(forward ? edge.end : edge.position);
            answer = 2;
            int next;
            int sense;
            if (forward) {
                if (!edge.hasPrevious) {
                    along = length;
                    break;
                }
                next = edge.previous;
                sense = edge.previousForward;
            } else {
                if (!edge.hasNext) {
                    along = length;
                    break;
                }
                next = edge.next;
                sense = edge.nextForward;
            }
            if (next == -1) {
                along = length;
                break;
            }
            const PathPoint00b0bbf0 &other = way->edges[next];
            if (!(other.flags & mask)) {
                answer = 3;
                along = length;
                break;
            }
            if (record->unknown20) {
                const Float4A ahead = wayOf(edge, forward);
                const Float4A after = wayOf(other, sense);
                Float4A from; /* derived name */
                FUN_01343bb0(&from, ahead, reversed(edge.node->unknown140.xyzw.unaligned()));
                const float fromScale = unitScale(from.x * from.x + from.z * from.z);
                Float4A to; /* derived name */
                FUN_01343bb0(&to, after, reversed(other.node->unknown140.xyzw.unaligned()));
                const float toScale = unitScale(to.x * to.x + to.z * to.z);
                const Float4A flatFrom(from.x * fromScale, 0.0f, from.z * fromScale, 0.0f);
                Float4A facing; /* derived name */
                FUN_01343bb0(&facing, edge.direction,
                             reversed(edge.node->unknown140.xyzw.unaligned()));
                const float facingScale = unitScale(facing.x * facing.x + facing.z * facing.z);
                const Float4A flatTo(to.x * toScale, 0.0f, to.z * toScale, 0.0f);
                const float across =
                    facing.z * facingScale * flatFrom.x - facing.x * facingScale * flatFrom.z;
                const float side = across * unitScale(across * across);
                const Object0020d4b0 arc(flatFrom, flatTo);
                const Float4A turn = arc.rotation.xyzw;
                const float angle = side >= 0.0f ? anglesOf(turn).y : -anglesOf(turn).y;
                if (angle < record->lower || angle > record->upper) {
                    answer = 4;
                    along = length;
                    break;
                }
            }
            along -= length;
            index = next;
            forward = sense;
            if (along <= 1e-5f) {
                answer = 1;
                along = 0.0f;
                break;
            }
        }
    } else {
        place = record->target; /* its w is read here alone (0x7a599f) */
    }
    record->unknown2c = answer;
    record->found = index;
    record->unknown50 = forward;
    record->unknown34 = along;
    record->point = place;
}
