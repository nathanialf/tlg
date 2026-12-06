/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The gather starts empty: no entries, none taken. */
ConstraintGather000c5e30::ConstraintGather000c5e30() : numEntries10(0), unknown14(0) {}

/* One constraint gathered on its own and its jacobians built at once (the
 * immediate constraint's path): the first argument is the context the
 * build runs in (0xc5340's first). */
void FUN_000c5d40(void *argument1, hknpWorld *world, hknpConstraint *constraint, void *argument4,
                  hkBlockStream *streamA, hkBlockStream *streamB, void *argument7)
{
    ConstraintGather000c5e30 gather;
    gather.FUN_000c5e30(world, constraint, 1);
    FUN_000c5340(static_cast<hknpWorldContextPool::Context *>(argument1), world, constraint,
                 &gather, 0, gather.entries.getSize() - 1, argument4, streamA, streamB, argument7);
}
