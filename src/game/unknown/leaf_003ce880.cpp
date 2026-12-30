/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_float4a_sums.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016aeab0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived name: the way along an edge from its first node to its second, of
 * unit length with no test of the length, the second's w kept; zero where a
 * node is missing. Not Object016aeab0::direction(): the second node is read
 * only behind the first one's test (0x3ceb82 to 0x3ceb9b) and the w is the
 * second's (0x3cecb3, 0x3ced54) */
static inline Float4A wayAlong(const Object016aeab0 *edge)
{
    if (!edge->first() || !edge->second())
        return Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    const Float4A &from = edge->first()->unknown120;
    const Float4A &to = edge->second()->unknown120;
    const Float4A step(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
    const float scale = 1.0f / sqrtf(step.x * step.x + step.y * step.y + step.z * step.z);
    return Float4A(scale * step.x, scale * step.y, scale * step.z, step.w);
}

/* the script C function "CondorBuildFreemovePathFromCmnPath" (FUN_002212a0
 * registers it, 0x222dd4): for a condor (first argument), a path (second)
 * and two points (third and fourth; the last is read and not used), with
 * the path generator on an edge of the common path: the point is laid on
 * the edge's line, on the side the condor faces, and put in a list of its
 * own; the path is built from the generator's own line. Pushes what the
 * build gives; returns 1, or 0 without a condor, a path or an edge. */
// NONMATCHING: 2038 bytes for 2073 (round 3088D, run r1120, linked in a mini with its callees'
// units). The two nodes' tests stand apart as in the base (0x3ceb82, 0x3ceb9b). Left: the direction
// chosen is kept whole in the frame in the base (0x3cedc6 to 0x3cedde, 0x3cedec to 0x3cedfe) with
// the second node's w (0x3cecb3, 0x3ced54), and is not here.
int FUN_003ce880(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *second = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    if (!second || !second->isKindOf(D_57dad78))
        return 0;
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(second);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    const Object016aeab0 *edge = holder->cmnEdge.get();
    if (!edge)
        return 0;
    Float4A position;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &position);
    Float4A goal;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8edb0(&fourth, &goal);
    float front = holder->curAnimZProgress * 3.0f;
    if (!(front > holder->cutFrontLen))
        front = holder->cutFrontLen;
    if (!(front < holder->unknown454))
        front = holder->unknown454;
    holder->array3af0.removeAll();
    holder->unknown3b08 = -1;
    Array01343a80<Float4A> points;
    Float4A direction;
    const Object016aea40 *start;
    const Float4A level = levelDirection(wayAlong(edge));
    if (level.x * condor->dirXZ.x + level.z * condor->dirXZ.z > 0.0f) {
        direction = wayAlong(edge);
        start = edge->first();
    } else {
        direction = wayAlong(edge) * -1.0f;
        start = edge->second();
    }
    const Float4A &from = start->unknown120;
    const float along =
        dotProductXYZ(Float4A(position.x - from.x, position.y - from.y, position.z - from.z, 0.0f),
                      wayAlong(edge));
    points.push(from + direction * along);
    const int built =
        FUN_00ab2fb0(&holder->line4f8, path, &holder->array3af0, &holder->unknown3b08, front,
                     holder->cutFrontLen, holder->totalBackLen, path->Interval);
    pushInteger(state, built);
    return 1;
}
