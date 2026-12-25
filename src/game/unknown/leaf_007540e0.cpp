/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_request00759270.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what two walks from an edge answered, one each way: whether
 * each was answered, where, and the number FUN_007a5aa0 sets beside it */
struct Answers007540e0 { /* derived name */
    int hasFound[2];     /* +0x0 */
    float found[2];      /* +0x8 */
    int unknown10[2];    /* +0x10 */
};

/* derived names: what the two functions below fill: FUN_00753b90 writes +0x0
 * to +0x67 (0x753e8d to 0x7540ac), FUN_007540e0 the two groups behind */
struct Target007540e0 { /* derived name */
    u8 unknown0[0x7c];
    Answers007540e0 answers;      /* +0x7c: the walks with the first flags */
    Answers007540e0 otherAnswers; /* +0x94: the walks with the other flags */
};

/* derived names: the owner of the edges walked */
struct Object007540e0 { /* derived name */

    void FUN_00753b90(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &point, const Float4A &turn, const Float4A &position,
                      const Float4A &d); /* derived name */
    void FUN_007540e0(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &point, const Float4A &turn, const Float4A &position,
                      const Float4A &d, int flags, int otherFlags); /* derived name */

    u8 unknown0[0x8];
    int flags; /* +0x8: used where the caller gives none */
    u8 unknownc[0x94];
    const PathPoint00b0bbf0 *edges; /* +0xa0 */
};

/* derived name: a point put through a matrix, w 1, as func_00a104a0.cpp's */
static inline Float4 transformPoint(const Matrix01343890 &matrix, const Float4 &point)
{
    const Float4A *m = matrix.rows;
    return Float4(point.x * m[0][0] + point.y * m[1][0] + point.z * m[2][0] + m[3][0],
                  point.x * m[0][1] + point.y * m[1][1] + point.z * m[2][1] + m[3][1],
                  point.x * m[0][2] + point.y * m[1][2] + point.z * m[2][2] + m[3][2], 1.0f);
}

/* derived names: FUN_00753b90 with the same arguments; then, seen from the
 * rotation and the position, whether the edge runs to the side of x or away
 * from it, and the way walked from the point four times: that way and the
 * other with the first flags, that way and the other with the other flags.
 * Each request ends before the next is made and all four stand in one place
 * of the frame (their arrays are zeroed at 0x7543d5, 0x754579, 0x754723 and
 * 0x7548ca, freed from 0x754534, 0x7546d4, 0x754885 and 0x754a26). The last
 * two also say whether the edge has none of the other flags (0x754718) */
void Object007540e0::FUN_007540e0(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                                  const Float4A &point, const Float4A &turn,
                                  const Float4A &position, const Float4A &d, int flags,
                                  int otherFlags)
{
    FUN_00753b90(target, index, edge, point, turn, position, d);
    if (flags == 0)
        flags = this->flags;
    Matrix01343890 frame;
    FUN_01343890(&frame, turn, position);
    const Matrix01343890 back = inverse(frame);
    const int upward = transformPoint(back, edge->end).x >= transformPoint(back, edge->position).x;
    {
        Request00759270 request;
        request.index = index;
        request.upward = upward;
        request.point = point;
        request.id = flags;
        FUN_007a5aa0(edges, &request);
        target->answers.hasFound[0] = request.answered != 0;
        if (target->answers.hasFound[0]) {
            target->answers.found[0] = request.found;
            target->answers.unknown10[0] = request.unknown70;
        }
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = !upward;
        request.point = point;
        request.id = flags;
        FUN_007a5aa0(edges, &request);
        target->answers.hasFound[1] = request.answered != 0;
        if (target->answers.hasFound[1]) {
            target->answers.found[1] = request.found;
            target->answers.unknown10[1] = request.unknown70;
        }
    }
    const int isWithout = (edge->flags & otherFlags) == 0;
    {
        Request00759270 request;
        request.index = index;
        request.upward = upward;
        request.point = point;
        request.id = otherFlags;
        request.unknown8 = isWithout;
        FUN_007a5aa0(edges, &request);
        target->otherAnswers.hasFound[0] = request.answered != 0;
        if (target->otherAnswers.hasFound[0]) {
            target->otherAnswers.found[0] = request.found;
            target->otherAnswers.unknown10[0] = request.unknown70;
        }
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = !upward;
        request.point = point;
        request.id = otherFlags;
        request.unknown8 = isWithout;
        FUN_007a5aa0(edges, &request);
        target->otherAnswers.hasFound[1] = request.answered != 0;
        if (target->otherAnswers.hasFound[1]) {
            target->otherAnswers.found[1] = request.found;
            target->otherAnswers.unknown10[1] = request.unknown70;
        }
    }
}
