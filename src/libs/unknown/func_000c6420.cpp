/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived names: the gather emptied for its next use: the array's storage
 * freed (hkSetIntFloatPair's cleanup 0x15020 is the same body), then the
 * count and the int after it cleared (the count's store merged with the
 * array's flags, `mov qword [rbx+0xc], 0x80000000`). */
void ConstraintGather000c5e30::FUN_000c6420()
{
    entries.clearAndDeallocate();
    numEntries10 = 0;
    unknown14 = 0;
}
