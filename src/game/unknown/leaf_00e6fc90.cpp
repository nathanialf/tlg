/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_holder00c8b1f0.h"
#include "tlg_game_object016b89c8.h"
#include "tlg_game_object016bda38.h"
#include "tlg_hks_gameapi.h"

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived names: a request for the resource a name names, with the
 * function called for it (func_00b74520.cpp) */
void *FUN_00e96620(void *loader, const Name &name, void (*done)(void *, void *, const Name &),
                   void *argument, int unknown, int unknown2);

/* derived name: Lua's luaL_ref (leaf_00dee8f0.cpp) */
int FUN_00d919f0(lua_State *s, int table);

/* derived name: the next request's number (0x593aa78) */
static int D_593aa78;

/* FUN_00e6fc90: the script's "Load" (the name FUN_00e705b0 registers it
 * under): Load(name) pushes the object the name names, found or made now;
 * Load(name, function) asks the loader for it, keeps the function in the
 * registry for the answer and pushes the request's number. derived name */
// NONMATCHING: 50/297 in a mini with func_00cbb000.cpp (threadMayUse), 1164 bytes of 1157;
// 3 compiles. Equal to 0xe6fd61 (the head, the string, the copy of the second argument, the
// function test, luaL_ref). Residuals: (1) the requests' holder (+0x40 of the game): the base
// keeps it in r15 across operator new and stores it to its slot on both edges of the first
// exchange (0xe6fd88, 0xe6febd), this build stores it at once; the exchange's loop and the
// release are laid after the synchronous path in the base (0xe6feb8), in line here; the
// growth's registers follow (the holder in rsi there, rdi here); (2) the name handed to
// FUN_00e96620: the base keeps its index in ebx across the call and releases it from the
// register (0xe700a0), this build reads it again from its slot: a hypothesis, nothing
// compiled: the link stage knows FUN_00e96620 (no unit) only reads the name. Excluded by
// bytes: the reference emptied by clear() or by set() of a null (the same code), the type test
// of the third value through lua_type (admits the tag 6: `bt` of 0x640), a named Name in the
// request's block (released after the number's push; the base releases it before, 0xe700a0).
// FORM TO REVIEW: the callback's cast to the loader's function type (FUN_00c8b1f0's row has
// two parameters, the loader's declaration three).
int FUN_00e6fc90(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count <= 0 || typeAtUnchecked(state, 1) != 4)
        return 0;
    const char *string = stringAtUnchecked(state, 1);
    if (count >= 2) {
        pushValue(state, 2);
        if (isFunctionAt(state, 3)) {
            const int function = FUN_00d919f0(state, LUA_REGISTRYINDEX);
            Object016b89c8 *requests = D_5938c40->unknown40;
            Holder00c8b1f0 *request = new Holder00c8b1f0;
            request->function = function;
            request->unknown8.set(static_cast<Object016b9108 *>(0));
            request->unknown10 = 0;
            request->id = D_593aa78++;
            requests->addRequest(request);
            Member05938c40_38 *loader = D_5938c40->unknown38;
            const unsigned name = Name::intern(string);
            loader->requested = 1;
            FUN_00e96620(loader->loader, Name(name),
                         (void (*)(void *, void *, const Name &))FUN_00c8b1f0, request, 0, 0);
            pushInteger(state, request->id);
            return 1;
        }
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state, 2);
        FUN_00c8c290(&reader, &object);
    }
    Name name(Name::intern(string));
    Object016b9108 *object = usableNamed(name);
    if (!object && !FUN_00d44120(D_5938c40->unknown38, &object, name, 0))
        return 0;
    FUN_00c89360(state, object);
    return 1;
}
