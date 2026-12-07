/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object003319f0.h"
#include "tlg_game_record057cb848.h"

/* derived names: a point of a path (FUN_002d6fc0 reads its position at +0x0
 * and a second vector at +0x10) and a point of what it makes of one (0x50
 * bytes, 16-byte aligned); neither is traced further here */
struct PathPoint002d6fc0 /* derived name */
{
    Float4A position;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
};

struct Waypoint002d6fc0 /* derived name */
{
    Float4A position;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    u64 unknown40;     /* +0x40 */
    int unknown48;     /* +0x48 */
};

/* derived names: the set of numbered names at +0x100 of the owner: a mask of
 * the numbers in use at +0x18 and the name they are made from at +0x20;
 * FUN_00370c20 takes the first free number and gives back its name */
struct Slots00370c20 /* derived name */
{
    u8 unknown0[0x18];
    u64 used;  /* +0x18 */
    Name base; /* +0x20 */
};

struct Owner00370e40 /* derived name */
{
    u8 unknown0[0x100];
    Slots00370c20 slots; /* +0x100 */
};

/* derived names: what FUN_002d8aa0 makes, its flags at +0x289 */
struct Made002d8aa0 /* derived name */
{
    u8 unknown0[0x289];
    u8 flags; /* +0x289 */
};

Name *FUN_00370c20(Slots00370c20 *slots); /* derived name (0x21e bytes, not written) */
void FUN_002d6fc0(const Array05943280<PathPoint002d6fc0> *path,
                  Array05943280<Waypoint002d6fc0> *points, int start); /* derived name */
Made002d8aa0 *FUN_002d8aa0(const char *name, const char *kind, Object003319f0 *object,
                           Array05943280<Waypoint002d6fc0> *forward,
                           Array05943280<Waypoint002d6fc0> *backward, int mode); /* derived name */

/* derived names: takes a numbered name from the owner's set (0 when none
 * is free); when that name has a string and the object a node holding a
 * record of D_57cb848's type, the record's entry for the kind (its first
 * entry for a kind it does not hold) gives the point both paths start from
 * (at most the first path's last), each path is made into points and
 * FUN_002d8aa0 makes the thing from the name, the kind, the object, both
 * point lists and the mode; the name is stored in `out`, and with `mark`
 * the thing made gets bit 2 of +0x289. Returns 1. */
// NONMATCHING: 54/230, 814 bytes for 857 in a mini with leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp (the arrays'
// release and heap index inline there). The entry's loop is the base's (round 1455B: unsigned counter, at(int),
// the name on the left). Left: the start's minimum, which the base keeps as a select of two addresses (`last` in
// a stack slot, `cmovl rcx, r14` then one load, 0x370fff) where this build hoists the test and selects values
// (`cmovle; test; cmovs`): the base's load of entry->start for the test is in the block before the minimum's,
// so nothing in the minimum's own block proves the start's address loadable; and the registers from the
// entry on (forwardPath in a stack slot here, the object in r13 for r12). Next: the minimum's block.
int FUN_00370e40(Owner00370e40 *self, Object003319f0 *object,
                 const Array05943280<PathPoint002d6fc0> *forwardPath,
                 const Array05943280<PathPoint002d6fc0> *backwardPath, Name *out, int mode,
                 const Name &kind, int mark) /* derived name */
{
    Name *name = FUN_00370c20(&self->slots);
    if (!name)
        return 0;
    const char *wanted = kind.string();
    Made002d8aa0 *made = 0;
    const char *string = name->string();
    if (string && object && object->unknown28) {
        Record057cb848 *record =
            static_cast<Record057cb848 *>(FUN_00c57870(object->unknown28, D_57cb848, 0));
        if (record) {
            Entry057cb848 *entry = record->entry(Name(Name::intern(wanted)));
            Array05943280<Waypoint002d6fc0> forward;
            int last = forwardPath->size() - 1;
            int start = 0;
            if (entry->start >= 0)
                start = std::min(last, entry->start);
            FUN_002d6fc0(forwardPath, &forward, start);
            Array05943280<Waypoint002d6fc0> backward;
            FUN_002d6fc0(backwardPath, &backward, start);
            made = FUN_002d8aa0(string, wanted, object, &forward, &backward, mode);
        }
    }
    *out = *name;
    if (mark && made)
        made->flags |= 4;
    return 1;
}
