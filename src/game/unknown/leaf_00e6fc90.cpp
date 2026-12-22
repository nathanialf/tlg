/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_holder00c8b1f0.h"
#include "tlg_game_loader013b7c50.h"
#include "tlg_game_object016b89c8.h"
#include "tlg_game_object016bda38.h"
#include "tlg_hks_gameapi.h"

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived name: Lua's luaL_ref (leaf_00dee8f0.cpp) */
int FUN_00d919f0(lua_State *s, int table);

/* derived name: the next request's number (0x593aa78) */
static int D_593aa78;

/* FUN_00e6fc90: the script's "Load" (the name FUN_00e705b0 registers it
 * under): Load(name) pushes the object the name names, found or made now;
 * Load(name, function) asks the loader for it, keeps the function in the
 * registry for the answer and pushes the request's number. derived name */
// NONMATCHING: mini of 36 units (round 2164C, 2 compiles): one difference left, 1167 bytes of 1157, all
// else equal in the base's order. The requests' holder (+0x40 of the game) is read into r15 before
// operator new and stored to its slot on both edges of the first exchange (0xe6fd88, 0xe6febd); this
// build stores it at once (the greedy allocator's region split of that one range costs the same as its
// spill and is not taken), and the exchange's loop, laid after the synchronous path in the base
// (0xe6feb8) because its other edge got the store's block, stands in line here.
// Excluded by bytes: the reference emptied by clear() or by set() of a null (the same code), the type
// test of the third value through lua_type (admits the tag 6: `bt` of 0x640).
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
            Object016b89c8 *requests = D_5938c40->functions;
            Holder00c8b1f0 *request = new Holder00c8b1f0;
            request->function = function;
            request->unknown8.set(static_cast<Object016b9108 *>(0));
            request->unknown10 = 0;
            request->id = D_593aa78++;
            requests->addRequest(request);
            D_5938c40->unknown38->request(string, FUN_00c8b1f0, request, 0, 0);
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
