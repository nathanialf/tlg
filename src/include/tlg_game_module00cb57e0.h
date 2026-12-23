/* src/include/tlg_game_module00cb57e0.h: a script module: a file's named
 * functions entered under the file's name in the list of every module, which
 * FUN_00cb57e0 and FUN_00cb58b0 search by name (game region;
 * docs/TARGETS.md). The function names are the strings of the tables
 * ("ModuleInitialize", "ModuleRelease", ...); every other name here is
 * derived. */
#ifndef TLG_GAME_MODULE00CB57E0_H
#define TLG_GAME_MODULE00CB57E0_H

#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_mutex.h"

/* derived name: one entry of a module's table, 16 bytes: the name the
 * function is looked up by and the function (called with no argument by
 * FUN_00cb57e0 for "ModuleInitialize"; the entries' own signatures differ) */
struct ModuleFunction00cb57e0 {
    const char *name;   /* +0x0 */
    void (*function)(); /* +0x8 */
};

/* derived name: a module, 0x28 bytes, made by each file's static initializer
 * (the 11 callers of the constructor, 0xcb5760) and taken out of the list by
 * its destructor (0xcb57b0) at exit. Pushed at the head of the list: the old
 * head's back link points at the module's next field, the module's at the
 * head. */
class Module00cb57e0
{
  public:
    Module00cb57e0(const char *name, const ModuleFunction00cb57e0 *functions, int functionCount);
    ~Module00cb57e0();

    Module00cb57e0 *next;                    /* +0x0 */
    Module00cb57e0 **pprev;                  /* +0x8 */
    const char *name;                        /* +0x10 */
    const ModuleFunction00cb57e0 *functions; /* +0x18 */
    u32 functionCount;                       /* +0x20 */
};

extern Module00cb57e0 *D_5945880; /* derived name: the first module */

/* derived names: an open module, 16 bytes, made by FUN_00cb57e0
 * (leaf_00cb57e0.cpp) and deleted by closeModule; counted by its users at
 * +0x8 while it is in a pool's objects in use (FUN_00cb5ce0) */
struct ModuleHandle00cb57e0 { /* derived name */
    Module00cb57e0 *module;   /* +0x0 */
    int users;                /* +0x8 */
};

/* derived names: a pool of open modules under a recursive mutex: those in
 * use at +0x18, those given back at +0x30 (FUN_00cb5ce0; 0xcff9f0 closes
 * the given-back ones) */
struct Pool00cb5ce0 { /* derived name */
    /* in line in FUN_00c32940 (0xc329d6 to 0xc32afd): the mutex made, then
     * the command "module" registered unless there is one */
    Pool00cb5ce0();

    Mutex013847e0 mutex; /* +0x0 */
    /* both with a lock of their own, made free when FUN_00c32940 makes the
     * pool (+0x2c, 0xc32a29; +0x44, 0xc32a55) */
    Array01343a80<ModuleHandle00cb57e0 *> used;  /* +0x18 */
    Array01343a80<ModuleHandle00cb57e0 *> freed; /* +0x30 */
};

/* derived name: where the open module of a name is in a list, or -1: the
 * name's pointer compared before its text, the list indexed as find()
 * indexes (three sites: 0xcb58f7 and 0xcb5955 in FUN_00cb58b0, 0x13ad95e
 * in FUN_013ad7b0: `cmp rsi, r12; je`, strcmp, `inc; cmp; jb`, then `test;
 * js` on the result) */
inline int findModule(const Array05943280<ModuleHandle00cb57e0 *> &list, const char *name)
{
    for (unsigned i = 0; i < list.size(); ++i) {
        const char *moduleName = list.at(i)->module->name;
        if (moduleName == name || strcmp(name, moduleName) == 0)
            return i;
    }
    return -1;
}

/* derived name: a module of the list opened by its name (leaf_00cb57e0.cpp):
 * a new handle with no user, after the module's "ModuleInitialize"; null
 * for an empty name or a name no module has */
ModuleHandle00cb57e0 *FUN_00cb57e0(const char *name);

/* derived name: an open module's function of a name, null when it has
 * none (in line four times in FUN_00cff180: 0xcff370, 0xcff4d0, 0xcff555,
 * 0xcff637) */
inline void (*moduleFunction(const ModuleHandle00cb57e0 *handle, const char *name))()
{
    const Module00cb57e0 *module = handle->module;
    const ModuleFunction00cb57e0 *function = module->functions;
    for (size_t i = 0; i < module->functionCount; i++, function++) {
        if (strcmp(name, function->name) == 0)
            return function->function;
    }
    return 0;
}

/* derived names: the open module of the name taken from the pool, or
 * opened (FUN_00cb57e0) and entered in it: with `use` set the caller is one
 * user of it (FUN_00c1a0c0), else it has none and waits among the
 * given-back ones (FUN_013ad7b0's "load") */
ModuleHandle00cb57e0 *FUN_00cb58b0(Pool00cb5ce0 *pool, const char *name, int use);

/* derived name: an open module given back to the pool by one user
 * (leaf_00cb5ce0.cpp) */
void FUN_00cb5ce0(Pool00cb5ce0 *pool, ModuleHandle00cb57e0 *item);

/* derived name: a module opened by FUN_00cb57e0 closed: its function named
 * "ModuleRelease" called when it has one, then the handle deleted
 * (inlined four times in 0xcff810) */
inline void closeModule(ModuleHandle00cb57e0 *handle)
{
    if (!handle)
        return;
    const Module00cb57e0 *module = handle->module;
    const ModuleFunction00cb57e0 *function = module->functions;
    for (size_t i = 0; i < module->functionCount; i++, function++) {
        if (strcmp("ModuleRelease", function->name) == 0) {
            if (function->function)
                function->function();
            break;
        }
    }
    delete handle;
}

#endif
