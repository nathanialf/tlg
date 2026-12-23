/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived names: one record of a path's history: the path's points, a
 * vector, a kind and a name (0x40 bytes, 16-byte aligned: the block is
 * asked for with alignment 0x10 at 0x3d8576). A point is the
 * engine's plain vector, copied whole: a record's copy takes them over in
 * one memcpy (0x3d867b), into a block made through the owner its header
 * names (0x3d862b: `movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx,
 * 0xa`), the append is one aligned 16-byte load and store (0x3d8800,
 * 0x3d880a) through the address made ahead of the growth (0x3d8763: a class
 * copied, not a vector register's load) and a record's block is given back
 * with no loop (0x3d84ae) */
struct Record003d8440 { /* derived name */

    Record003d8440() : kind(0), unknown38(0) {}

    Record003d8440(const Record003d8440 &other)
        : points(other.points, Array01343a80<FieldVector>::Owned()), base(other.base),
          kind(other.kind), name(other.name), unknown38(other.unknown38)
    {
    }

    Array01343a80<FieldVector> points; /* +0x0 */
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
        record.points.push(point->position());
}
