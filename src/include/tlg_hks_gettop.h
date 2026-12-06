/* src/include/tlg_hks_gettop.h: Havok Script's count of the running C
 * function's stack slots, the API function its assertion strings name
 * ("hksi_lua_gettop(from) >= n", tlg_hks.h's hksi_lua_xmove). Defined out of
 * line (hksi_lua_gettop.cpp): the link inlines it and the executable keeps
 * no copy. A unit that calls it sees a call at its own stage, so a frame
 * index made relative under `index > 0 ? ... : index` keeps its branch and
 * the reader's first store of the index until the link inlines the count
 * (0x470e01: `mov [rbp-0x30], esi` before `cmovle`, FUN_00470da0). */
#ifndef TLG_HKS_GETTOP_H
#define TLG_HKS_GETTOP_H

#include "tlg_hks.h"

int hksi_lua_gettop(lua_State *s);

#endif
