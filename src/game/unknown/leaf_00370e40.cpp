/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_condorai2controller.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_record002db4b0.h"
#include "tlg_game_record057cb848.h"
#include "tlg_game_slots00370c20.h"

/* derived names: what FUN_002d8aa0 makes, its flags at +0x289 */
struct Made002d8aa0 /* derived name */
{
    u8 unknown0[0x289];
    u8 flags; /* +0x289 */
};

void FUN_002d6fc0(const Array05943280<Float4A> *path, Array05943280<Record002db4b0> *points,
                  int start); /* derived name (leaf_002d6fc0.cpp) */
Made002d8aa0 *FUN_002d8aa0(const char *name, const char *kind, Object016a8430 *object,
                           Array05943280<Record002db4b0> *forward,
                           Array05943280<Record002db4b0> *backward, int mode); /* derived name */

/* derived names: takes a numbered name from the owner's set (0 when none
 * is free); when that name has a string and the object a node holding a
 * record of D_57cb848's type, the record's entry for the kind (its first
 * entry for a kind it does not hold) gives the point both paths start from
 * (at most the first path's last), each path is made into points and
 * FUN_002d8aa0 makes the thing from the name, the kind, the object, both
 * point lists and the mode; the name is stored in `out`, and with `mark`
 * the thing made gets bit 2 of +0x289. Returns 1. */
// NONMATCHING: 18/230, 819 bytes for 857 in a mini with leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp (the arrays'
// release and heap index inline there; round 1797E: the two arrays are locked ones, the base's lock stores
// at 0x370fe0 and 0x371041; 54/230 in an older mini, 17/230 in this one before). The entry's loop is the base's (round 1455B: unsigned counter, at(int),
// the name on the left). Left: the start's minimum, which the base keeps as a select of two addresses (`last` in
// a stack slot, `cmovl rcx, r14` then one load, 0x370fff) where this build hoists the test and selects values
// (`cmovle; test; cmovs`): the base's load of entry->start for the test is in the block before the minimum's,
// so nothing in the minimum's own block proves the start's address loadable; and the registers from the
// entry on (forwardPath in a stack slot here, the object in r13 for r12). Next: the minimum's block.
// Round 1799E (one compile, the mini unchanged at 18/230): std::min (src/include/algorithm) is
// `b < a ? b : a` by reference; its compare loads entry->start in the select's own block when SROA
// runs, so SROA's select speculation finds the field loadable and `last` leaves the stack. The base
// kept both: the speculation refused there. FUN_013c99b0's note is the same divergence over a field
// and a local bound (`cmovl rdi, rsi; mov edx, [rdi]`), also unrowed: one class, two functions,
// for a region-wide look at the pipeline's SROA rather than a form at either site.
int FUN_00370e40(CondorAi2Controller *self, Object016a8430 *object,
                 const Array05943280<Float4A> *forwardPath,
                 const Array05943280<Float4A> *backwardPath, Name *out, int mode, const Name &kind,
                 int mark) /* derived name */
{
    Name *name = FUN_00370c20(&self->slots);
    if (!name)
        return 0;
    const char *wanted = kind.string();
    Made002d8aa0 *made = 0;
    const char *string = name->string();
    if (string && object && object->unknown28) {
        Record057cb848 *record = static_cast<Record057cb848 *>(
            FUN_00c57870(static_cast<Object016b85e0 *>(object->unknown28), D_57cb848, 0));
        if (record) {
            Entry057cb848 *entry = record->entry(Name(Name::intern(wanted)));
            Array01343a80<Record002db4b0> forward;
            int last = forwardPath->size() - 1;
            int start = 0;
            if (entry->start >= 0)
                start = std::min(last, entry->start);
            FUN_002d6fc0(forwardPath, &forward, start);
            Array01343a80<Record002db4b0> backward;
            FUN_002d6fc0(backwardPath, &backward, start);
            made = FUN_002d8aa0(string, wanted, object, &forward, &backward, mode);
        }
    }
    *out = *name;
    if (mark && made)
        made->flags |= 4;
    return 1;
}
