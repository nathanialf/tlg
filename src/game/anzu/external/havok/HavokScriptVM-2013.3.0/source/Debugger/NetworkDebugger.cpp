/* Havok Script's network debugger (NetworkDebugger.cpp, the file its
 * assertions name: HKS_NETWORK_DEBUGGER_FILE). */
#include "tlg_hks.h"

/* hks_lookupusereventid (the name from its assertion message): the index of
 * the debugger's user event of a name, -1 when there is none; no copy of it
 * is in the executable, the link inlined it into lookupusereventid
 * (FUN_00de4aa0) */
int hks_lookupusereventid(lua_State *s, const char *name)
{
    if (!(name != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xfeafca6a, "name != NULL", "hks_lookupusereventid",
               "You cannot look up a null event name.", HKS_NETWORK_DEBUGGER_FILE, 2207);
        __builtin_trap();
    }
    const HksNetworkDebugger *debugger =
        static_cast<const HksNetworkDebugger *>(s->global->debugger->user);
    for (int i = 0; i < debugger->m_userEventCount; i++) {
        if (strcmp(name, debugger->userEvents[i].name) == 0)
            return i;
    }
    return -1;
}
