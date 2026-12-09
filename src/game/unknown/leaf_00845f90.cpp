/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_job00d680b0.h"

#include <algorithm>

class Item00845f30; /* leaf_00845f30.cpp */

/* derived names: the task of the jobs FUN_00845780 makes, the vtable at
 * 0x16aef18 (stored at 0x845835): a range of count objects of a list from
 * index first and a float handed to each (FUN_00845f30, the jobs' function,
 * reads them at +0x10 to +0x20). A destructor that does nothing: slot 0
 * the complete destructor, slot 1 the deleting one (operator delete of the
 * object). */
class Object016aef18 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016aef18(const Array05943280<Item00845f30 *> *items_, float value_, int first_,
                   unsigned count_)
        : items(items_), value(value_), first(first_), count(count_)
    {
    }

    virtual ~Object016aef18();

    const Array05943280<Item00845f30 *> *items; /* +0x10 */
    float value;                                /* +0x18 */
    int first;                                  /* +0x1c */
    unsigned count;                             /* +0x20 */
};

Object016aef18::~Object016aef18() {}

/* derived name: the jobs' function (leaf_00845f30.cpp, where it takes the
 * task as its own view of it) */
struct Job00845f30;
void FUN_00845f30(Job00845f30 *job);

/* derived names: the object at 0x5938c40, seen from here: a float at
 * +0x194 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x194];
    float unknown194; /* +0x194 */
};

extern Object05938c40 *D_5938c40;

/* derived names: the object FUN_00845780 works on: a part at +0x98
 * (FUN_008458e0's), the list of objects at +0xb0 and a count at +0xc8 that
 * sizes the jobs' ranges */
struct Owner00845780 { /* derived name */
    u8 unknown0[0x98];
    u8 unknown98[0x18];                  /* +0x98: not traced */
    Array05943280<Item00845f30 *> items; /* +0xb0 */
    u8 unknowncc[0xc8 - 0xb0 - sizeof(Array05943280<Item00845f30 *>)];
    unsigned unknownc8; /* +0xc8 */
};

void FUN_008458e0(void *part); /* derived name; not traced */

/* derived name: the part at +0x98 brought up to date, then the list's
 * objects handed the float at +0x194 of the object at 0x5938c40 by jobs of
 * FUN_00845f30, each over a range of at least 16 objects (the count at
 * +0xc8 over 16, plus one), the last over what is left */
// NONMATCHING: 85/88 (tlg_game_job00d680b0.h's creator form; 82/88 before round 1674E made the group's ids
// volatile on the maker's evidence, see the header). Left: the release's -1 in edx, the base's ecx (0x845867):
// the post-RA anti-dependency breaker renames it here and not in the base, while the base DOES take the rename
// of the reload above (0x84583d, `mov edx, [rbp-0x5c]`): with -break-anti-dependencies=none (a classifier) the
// -1 is the base's and the reload is not. One function, both behaviours: the witness for the breaker's rule.
void FUN_00845780(Owner00845780 *self) /* derived name */
{
    FUN_008458e0(self->unknown98);
    const float value = D_5938c40->unknown194;
    const JobDescriptor00d680b0 descriptor(FUN_00845f30, 0);
    const unsigned size = std::max(self->unknownc8 / 16 + 1, 16u);
    int first = 0;
    for (unsigned left = self->items.size(); left != 0;) {
        const unsigned count = std::min(left, size);
        Job00d680b0 *job = FUN_00d680b0(descriptor);
        Object016aef18 *task = new (job->space()) Object016aef18(&self->items, value, first, count);
        job->attach(task);
        job->release();
        first += count;
        left -= count;
    }
}
