/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived names: one record of a path's history: the path's points, a
 * vector, a kind and a name (0x40 bytes, 16-byte aligned: the block is
 * asked for with alignment 0x10 at 0x3d8576) */
struct Record003d8440 { /* derived name */

    Record003d8440() : kind(0), unknown38(0) {}

    Array01343a80<Float4A> points; /* +0x0 */
    u8 unknown18[0x8];
    Float4A base;  /* +0x20 */
    int kind;      /* +0x30 */
    Name name;     /* +0x34 */
    u64 unknown38; /* +0x38: zero when the record is made */
};

/* derived names: what FUN_003d7fa0 hands its paths to (its `this`): the
 * records kept while the int at +0x4 is not zero, the sixteen latest at
 * +0x8 */
struct History003d8440 { /* derived name */
    int unknown0;
    int enabled;                           /* +0x4 */
    Array05943280<Record003d8440> records; /* +0x8 */
};

/* derived names: while recording, the oldest record dropped when there are
 * sixteen, then a record of the path appended: the vector, the kind and the
 * name given, and the point of each of the path's points from its head on
 * (FUN_003d7fa0 jumps here with the path's +0x2b0, 1 and its name) */
// NONMATCHING: 91/267, 1029 bytes against 1003 (round 1621S; mini with leaf_00ebf3f0.cpp,
// leaf_0139e0d0.cpp). The drop and the append's growth (pushOwned: the owner from the block's
// header, `cmp edx, 0xa`) are the base's. Left: the new record's copy of its points makes its block
// through the owner tag too (0x3d862b) and copies with one memcpy (0x3d867b), so the element is a
// trivially copied 16-byte aligned value, where Float4A's own copy constructor gives a loop and
// Array01343a80's copy reallocateBlock; and each point's +0x20 is read with an aligned move
// (`vmovaps xmm0, [r13]` at 0x3d8800) where PathPoint0051b980 types it Float4 (copied lane by
// lane here).
void FUN_003d8440(History003d8440 *self, Object016ab1d8 *path, const Float4A &base, int kind,
                  const Name &name) /* derived name */
{
    if (!self->enabled)
        return;
    if (self->records.size() >= 16)
        self->records.removeAt(0);
    self->records.pushOwned(Record003d8440());
    Record003d8440 &record = self->records.at(self->records.size() - 1);
    record.kind = kind;
    record.base = base;
    record.name = name;
    for (PathPoint0051b980 *point = path->head280; point;
         point = static_cast<PathPoint0051b980 *>(point->next0))
        record.points.push(Float4A(point->point));
}
