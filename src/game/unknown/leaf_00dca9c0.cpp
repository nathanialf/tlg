/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"
#include "tlg_libc.h"

/* derived names: a C function as this unit reads it (HksCClosure's +0x22
 * and +0x28): bit 1 of the byte at +0x22 set once the profiler has its
 * name, the name hksi_hks_setfname set at +0x28. For the header pass:
 * HksCClosure's unknown22. */
struct CClosure00dca9c0 { /* derived name */
    u8 unknown0[0x22];
    u8 flags; /* +0x22, derived name */
    u8 unknown23[0x5];
    HksString *name; /* +0x28 */
};

void FUN_00dcaba0(Writer00dcaee0 *writer, const void *object, const char *name,
                  size_t length); /* derived name */

/* derived names: a C function's name recorded by the profiler once: the
 * name set on it, else the name the running call has (hksi_lua_getstack at
 * level 0, then hksi_lua_getinfo "nSlu"); nothing when there is none.
 * Called from FUN_00dca840. */
void FUN_00dca9c0(Writer00dcaee0 *writer, lua_State *s,
                  CClosure00dca9c0 *function) /* derived name */
{
    if (function->flags & 2)
        return;
    if (HksString *name = function->name) {
        FUN_00dcaba0(writer, function, name->data, name->length());
        function->flags |= 2;
        return;
    }
    lua_Debug ar;
    if (hksi_lua_getstack(s, 0, &ar) && FUN_00d908f0(s, "nSlu", &ar) && ar.name) {
        FUN_00dcaba0(writer, function, ar.name, strlen(ar.name));
        function->flags |= 2;
    }
}
