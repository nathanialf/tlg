/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* derived name: the VM's report of a failed assertion (its id, the
 * expression, the function, the message, the file and the line), then the
 * trap. It has no address of its own: the link inlines it at every call
 * (the base's 559 reports all load their arguments as constants). Out of
 * line in its own unit, a report does not end the block in the caller's
 * unit stage: externalAllocate's report inside an allocation's retry loop
 * leaves the loop's header non-exiting, so LoopRotate keeps the allocation
 * as the header, the base's shape (cookbook 17980; FUN_00d98ac0,
 * FUN_00dc6090, FUN_00dc6280, FUN_00dbac50) */
void hksAssertFailed(unsigned id, const char *expression, const char *function, const char *message,
                     const char *file, int line)
{
    printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
           "%s() : \"%s\"\n\tat %s(%d)\n",
           id, expression, function, message, file, line);
    __builtin_trap();
}
