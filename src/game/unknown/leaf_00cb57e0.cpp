/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_module00cb57e0.h"

/* derived names: opens a module of the list at 0x5945880 by its name: a new
 * 16-byte handle holding the module, after the module's function named
 * "ModuleInitialize" (its table of names and functions at +0x18, the count
 * at +0x20) is called when it has one; null for an empty name or a name no
 * module has. */
ModuleHandle00cb57e0 *FUN_00cb57e0(const char *name) /* derived name */
{
    if (!name || !*name)
        return 0;
    for (Module00cb57e0 *module = D_5945880; module; module = module->next) {
        if (strcmp(name, module->name) == 0) {
            ModuleHandle00cb57e0 *handle = new ModuleHandle00cb57e0;
            handle->module = module;
            handle->users = 0;
            const ModuleFunction00cb57e0 *function = module->functions;
            for (size_t i = 0; i < module->functionCount; i++, function++) {
                if (strcmp("ModuleInitialize", function->name) == 0) {
                    if (function->function)
                        function->function();
                    break;
                }
            }
            return handle;
        }
    }
    return 0;
}

/* FUN_00cb58b0: the open module of the name, under the pool's mutex: the one
 * in use (one user more when `use` is set), else the one given back (taken
 * into use again with one user when `use` is set, else left there with
 * none), else opened now (FUN_00cb57e0) and entered in use with one user or
 * among the given-back ones with none; null when no module has the name.
 * derived name */
// NONMATCHING: 110/284, 887 B against 1061: the base has FUN_00cb57e0's body in line (0xcb5a45 to
// 0xcb5b51), this build calls it. MEASURED (1731E): with `inline` on FUN_00cb57e0's definition
// and nothing else changed this function is EQUAL single-unit (284 instructions, 1061 B).
// MEASURED (1732E): the hint is not the base's form: as an inline function of the header the
// opener is also in line at FUN_00cff180's four sites (leaf_00cff180.cpp: 1944 B, no call left;
// the base calls it at 0xcff316, 0xcff482, 0xcff51b, 0xcff5f9), and no copy is left for its row.
// The opener's cost at this call is 230 at the unit stage (clang -mllvm -inline-threshold=N on
// this unit, a diagnostic: the call is kept at 230 and gone at 231) against the plain threshold
// of 225: two instructions' worth (5 each) above `cost < 225`. NEXT: the opener's form whose
// unit-stage IR is two instructions cheaper with the same code (its row must stay equal), the
// link stage's cost at FUN_00cff180's sites staying at 225 or over.
ModuleHandle00cb57e0 *FUN_00cb58b0(Pool00cb5ce0 *pool, const char *name, int use)
{
    pool->mutex.lock();
    ModuleHandle00cb57e0 *handle;
    int index = findModule(pool->used, name);
    if (index >= 0) {
        handle = pool->used.at(index);
        if (use)
            ++handle->users;
    } else {
        index = findModule(pool->freed, name);
        if (index >= 0) {
            handle = pool->freed.at(index);
            if (use) {
                pool->freed.removeSwap(index);
                pool->used.push(handle);
                handle->users = 1;
            } else {
                handle->users = 0;
            }
        } else {
            handle = FUN_00cb57e0(name);
            if (handle) {
                if (use) {
                    handle->users = 1;
                    pool->used.push(handle);
                } else {
                    handle->users = 0;
                    pool->freed.push(handle);
                }
            }
        }
    }
    pool->mutex.unlock();
    return handle;
}
