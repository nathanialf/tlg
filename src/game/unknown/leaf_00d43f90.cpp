/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bda38.h"
#include "tlg_game_object05945a38.h"

/* derived names: finds the object of an entry in the record, written to
 * found; nonzero when found (0xd44120, 2,563 bytes, not written: `mov eax,
 * r13d` before its return) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry,
                 int mode); /* derived name */

/* derived names: drops the references the calling thread kept since its
 * list held mark of them (0xcbd3a0, not written) */
void FUN_00cbd3a0(Object05945a38 *owner, unsigned mark); /* derived name */

/* derived names: the object of an entry found in the record and put in the
 * reference (null when none is found), the references the thread keeps
 * meanwhile dropped again on a thread whose flag is set (its list's count
 * read before the search); answers whether it was found */
int FUN_00d43f90(Member05938c40_38 *record, AtomicRef0045c470<Object016b9108> *reference,
                 const Name &entry, int mode) /* derived name */
{
    unsigned mark = 0;
    if (D_16dc098)
        mark = D_16dc0a0->size();
    Object016b9108 *found;
    const int result = FUN_00d44120(record, &found, entry, mode);
    reference->set(result ? found : 0);
    if (D_16dc098)
        FUN_00cbd3a0(D_5945a38, mark);
    return result;
}
