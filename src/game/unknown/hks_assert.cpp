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
 * FUN_00dc6090, FUN_00dc6280, FUN_00dbac50). The VM headers' inlines report
 * through it (round 1635E), but for hksi_lua_remove, hksi_lua_getstack and
 * hksi_hksL_checktable, whose reports were in line in the base at the unit
 * stage (out of line they change FUN_00d95c10 and FUN_00db4540, rows, and
 * move FUN_00d91450, FUN_00d92440, FUN_00ddedd0 and FUN_00dee290 away);
 * the API layer's hksL_checktable, the check's other form, reports through
 * it (round 2068S) */
void hksAssertFailed(unsigned id, const char *expression, const char *function, const char *message,
                     const char *file, int line)
{
    printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
           "%s() : \"%s\"\n\tat %s(%d)\n",
           id, expression, function, message, file, line);
    __builtin_trap();
}
