/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The gather starts empty: no entries, none taken. */
ConstraintGather000c5e30::ConstraintGather000c5e30() : numEntries10(0), unknown14(0) {}

/* One constraint gathered on its own and its jacobians built at once (the
 * immediate constraint's path): the first argument is the context the
 * build runs in (0xc5340's first). The last argument arrives untyped and
 * is the element 0xc5340 takes as its tenth: its one caller (0x77320, in
 * 0x77250) hands the first element or null, and that function's bytes are
 * the base's only with this parameter a `void *` (137 of 140 instructions
 * with it typed as the element, measured in round 2442X), while the build
 * task (0x1551a0) needs 0xc5340's tenth typed. So the cast stands here,
 * where the value is handed on. */
void FUN_000c5d40(void *argument1, hknpWorld *world, hknpConstraint *constraint, void *argument4,
                  hkBlockStream *streamA, hkBlockStream *streamB, void *argument7)
{
    ConstraintGather000c5e30 gather;
    gather.FUN_000c5e30(world, constraint, 1);
    FUN_000c5340(static_cast<hknpWorldContextPool::Context *>(argument1), world, constraint,
                 &gather, 0, gather.entries.getSize() - 1, argument4, streamA, streamB,
                 static_cast<Elements000760c0::Element *>(argument7));
}
