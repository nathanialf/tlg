/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_joints0148a5e0.h"

/* derived name: each joint's parent of the model put in the array
 * (0xc139d0; its body is not written here) */
void FUN_00c139d0(Model0148a5e0 *model, Array01343a80<unsigned> *parents);

/* FUN_00c13820: the parents from the model; without entries given, the
 * model's transforms (+0x250, the entries at their +0x10) are the entries of
 * mode 1 and the passes run (keep cleared); the tables made from the heap,
 * then, unless keep is set, the entries copied into the mode's table (2:
 * +0x40, the second pass marked done, every entry marked 1; 1: +0x38, the
 * first pass done, every entry marked 2) and the passes run (a tail call of
 * FUN_00c14000); any other mode copies nothing */
// NONMATCHING: 13/117 in a mini with leaf_0139e0d0.cpp, 413 bytes for 429 (round 2054S, four compiles):
// the empty object's stores, the calls and the copies are the base's; the base computes the entries, the
// mode and keep as two nested selects before FUN_00c13de0 (`xor r15d, r15d; test r14; cmove r15d, edx;
// test r12; cmovne rcx, r12; cmovne r15d, edx`, 0xc138c0 to 0xc138dc: own tested first, then entries),
// then tests keep and the mode 2 before 1 (0xc1390d); here InstCombine folds the nested selects into one
// on (!entries && own) and keep's test into two branches, and the modes are tested 1 first. Lead: what
// keeps the two selects apart (the three values as phis of their own blocks after SimplifyCFG's
// FoldTwoEntryPHINode, with no InstCombine after it: dump -print-after=simplifycfg and instcombine on
// the unit). The caller FUN_0059ddc0 can only call this constructor (placement new) once it is rowed:
// its call is resolved through the row's symbol.
Object016b7e70::Object016b7e70(Owner05943280 *heap, Model0148a5e0 *model, int mode,
                               const Entry00c14000 *entries, int keep)
    : flags8(0), count(0), entries38(0), entries40(0), marks(0), first(0), second(0)
{
    FUN_00c139d0(model, &parents);
    Transforms00beee10 *transforms = model->transforms;
    const Entry00c14000 *own = transforms ? transforms->entries : 0;
    if (!entries) {
        if (own) {
            mode = 1;
            keep = 0;
        }
        entries = own;
    }
    FUN_00c13de0(this, heap, &parents);
    if (keep)
        return;
    if (mode == 2) {
        memcpy(entries40, entries, count * sizeof(Entry00c14000));
        second = 1;
        for (unsigned i = 0; i < count; ++i)
            marks[i] = 1;
        first = 0;
    } else if (mode == 1) {
        memcpy(entries38, entries, count * sizeof(Entry00c14000));
        first = 1;
        for (unsigned i = 0; i < count; ++i)
            marks[i] = 2;
        second = 0;
    } else {
        return;
    }
    FUN_00c14000(this);
}
