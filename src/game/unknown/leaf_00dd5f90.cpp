/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_hks_dumpstats (the name from its assertion message): the VM's sizes
 * printed through the global state's print function: the registry's array,
 * the globals' hash part, the interned strings' table and the most memory
 * ever allocated */
void FUN_00dd5f90(lua_State *s)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xab54623a, "s != NULL", "hksi_hks_dumpstats",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 584);
        __builtin_trap();
    }
    HksGlobal *global = s->global;
    HksGlobal::PrintFunction print = global->print;
    const int registrySize = FUN_00db9aa0(global->registry.value.table);
    const int globalsSize = s->globalTable.value.table->mask + 1;
    const int stringsUsed = global->strings.count;
    const int stringsAllocated = global->strings.mask + 1;
    const char *name = FUN_00d964f0(global->mainThread);
    const size_t peakKilobytes = s->global->peakMemory >> 10;
    print(s, "HavokScriptVM:               %s\n", name);
    print(s, "Registry Array Size:  %d\n", registrySize);
    print(s, "Globals Hash Size:    %d\n", globalsSize);
    print(s, "Intern String Table:  %d allocated, %d used\n", stringsAllocated, stringsUsed);
    print(s, "Max memory allocated: %d kilobytes\n", peakKilobytes);
    print(s, "\n");
}
