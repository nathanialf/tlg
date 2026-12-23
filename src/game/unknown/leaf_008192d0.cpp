/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ae890.h"
#include "tlg_hks.h"

/* derived names: a game object as the table holds it: an int at +0x30
 * whose objects count only when it is nonzero (GetNumGameObject: `cmp
 * dword [rsi+0x30], 1; sbb r12d, -1`), the subtype's name at +0x58
 * (compared with the second argument's, `cmp [rsi+0x58], r9d`) and flags at
 * +0x5c, bit 0 of which FindGameObject's third argument skips. The
 * table's arrays hold them as references to the root class (their
 * destructor is Array05943280<Ref00503fb0<Object016b9108>>'s, 0x134f620). */
class GameObject008192d0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
    u8 unknown34[0x24];
    Name subType58; /* +0x58 */
    u32 flags5c;    /* +0x5c */
};

/* derived name: the complete destructor: FUN_008193f0 first, then the
 * members' destructors, the table's inlined. FUN_008196c0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ae890::~Object016ae890()
{
    FUN_008193f0();
}

/* derived name: an object taken out of the table (0x3d1 bytes, not
 * written) */
void FUN_00819d60(Object016ae890 *objects, Object016b9108 *object);

/* derived names: the two script functions unregistered (the second
 * registered first), the held references released and their block let go,
 * every object only the table still holds taken out (each type's objects
 * from the last), then the table emptied */
void Object016ae890::FUN_008193f0()
{
    FUN_00c89a10(D_5938c40->functions, "GetNumGameObject");
    FUN_00c89a10(D_5938c40->functions, "FindGameObject");
    held10.clear();
    ObjectsByType008192d0::Iterator it(types);
    while (ObjectsByType008192d0Entry *entry = it.next()) {
        Array05943280<Ref00503fb0<Object016b9108>> *objects = entry->objects;
        for (int i = objects->size() - 1; i >= 0; --i)
            if (objects->at(i).get()->references == 1)
                FUN_00819d60(this, objects->at(i).get());
    }
    types.clear();
}

int FUN_008196e0(lua_State *state); /* derived name: "FindGameObject" */
int FUN_00819b40(lua_State *state); /* derived name: "GetNumGameObject" */

/* derived names: the game's object, as far as the table of objects by type
 * its creator FUN_008191e0 makes (read at +0x48 by the two script
 * functions) */
struct Objects057c9390 { /* derived name */
    u8 unknown0[0x48];
    Object016ae890 *objects48; /* +0x48 */
};

extern Objects057c9390 *D_57c9390;

/* derived name: the creator: the object built (operator new without a
 * test), then its two script functions registered (both defined below).
 * The four stores of +0x838 to +0x848 stay apart as the base's since the
 * lock word is volatile (round 559D, tlg_game_creation.h). Equal in a
 * module with leaf_0139e0d0.cpp (currentHeapIndex, which the link inlines)
 * but for the TLS access's form (round 1019B). */
Object016ae890 *FUN_008191e0() /* derived name */
{
    Object016ae890 *objects = new Object016ae890;
    FUN_00c87e30(D_5938c40->functions, "FindGameObject", FUN_008196e0,
                 "<object array> = FindGameObject( typeName[, subTypeName] )");
    FUN_00c87e30(D_5938c40->functions, "GetNumGameObject", FUN_00819b40,
                 "integer = GetNumGameObject( typeName[, subTypeName] )");
    return objects;
}

/* derived name: Lua's lua_isstring, an int as Lua has it: whether an argument
 * holds a string or a number (0x8197ff to 0x819815: `cmp ecx, 2; sbb ecx,
 * ecx; and ecx, 1`, tested at 0x8198b5) */
static inline int isString(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return 0;
    const int type = value->type & 0xf;
    return type == 3 || type == 4;
}

/* derived names: the script C function "FindGameObject" ("<object array> =
 * FindGameObject( typeName[, subTypeName] )"): a new table of the objects of
 * the type the first argument names, keyed from 1; with a second argument
 * that is a string only those of that subtype; a true third argument skips
 * the objects whose flag 0x1 at +0x5c is set, and with it or without a true
 * fourth the objects whose int at +0x30 is zero. No result without an
 * argument, the table (left empty) for an unknown type. The second's test
 * is an int (`sbb ecx, ecx; and ecx, 1` at 0x819813) that becomes the flag
 * between the third argument and the fourth: the base tests it on each way
 * out of the fourth's count test and of its reading (the constants set
 * apart at 0x81984c, 0x81989a and 0x8198a2), which neither a flag made
 * before the third (one `setb`) nor one made after the fourth (one test)
 * gives. */
int FUN_008196e0(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count <= 0)
        return 0;
    FUN_00d91880(state, 0, 0);
    Array05943280<Ref00503fb0<Object016b9108>> *objects =
        D_57c9390->objects48->types.find(nameArgument(state, 1));
    if (!objects)
        return 1;
    bool unflagged = false; /* derived name */
    bool bySubType = false;
    bool all = false; /* derived name */
    const char *string = 0;
    if (count >= 2) {
        const int isText = isString(state, 2); /* derived name */
        unflagged = count > 2 && toBoolean(state, 3);
        bySubType = isText != 0;
        if (count >= 4)
            all = toBoolean(state, 4);
        if (bySubType) {
            HksObject *value = state->base + 1;
            string = value < state->top ? FUN_00db6b20(state, value, 0) : 0;
        }
    }
    Name subType(Name::intern(string));
    const unsigned size = objects->size();
    for (unsigned i = 0, key = 1; i < size; ++i) {
        GameObject008192d0 *object = static_cast<GameObject008192d0 *>(objects->at(i).get());
        if (bySubType && !(object->subType58 == subType))
            continue;
        if (unflagged && (object->flags5c & 1))
            continue;
        if ((unflagged || !all) && !object->unknown30)
            continue;
        pushInteger(state, key);
        FUN_00c89360(state, object);
        setTable(state);
        ++key;
    }
    return 1;
}

/* derived names: the script C function "GetNumGameObject" ("integer =
 * GetNumGameObject( typeName[, subTypeName] )"): the count of the objects of
 * the type the first argument names whose int at +0x30 is nonzero, with a
 * second argument only those of the subtype its string names; 0 without an
 * argument or for an unknown type. */
int FUN_00819b40(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count <= 0) {
        pushInteger(state, 0);
    } else {
        Array05943280<Ref00503fb0<Object016b9108>> *objects =
            D_57c9390->objects48->types.find(nameArgument(state, 1));
        int found = 0;
        if (objects) {
            HksObject *value = state->base + 1;
            Name subType(count >= 2
                             ? Name::intern(value < state->top ? FUN_00db6b20(state, value, 0) : 0)
                             : 0);
            const unsigned size = objects->size();
            for (unsigned i = 0; i < size; ++i) {
                GameObject008192d0 *object =
                    static_cast<GameObject008192d0 *>(objects->at(i).get());
                if ((count < 2 || object->subType58 == subType) && object->unknown30)
                    ++found;
            }
        }
        pushInteger(state, found);
    }
    return 1;
}
