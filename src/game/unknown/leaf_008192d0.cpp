/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ae890.h"
#include "tlg_hks.h"

/* derived name: the complete destructor: FUN_008193f0 first, then the
 * members' destructors, the table's inlined. FUN_008196c0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ae890::~Object016ae890()
{
    FUN_008193f0();
}

/* derived name: an object taken out of the table, below */
void FUN_00819d60(Object016ae890 *objects, Object016b9108 *object);

/* derived names: the two script functions unregistered (the second
 * registered first), the held references released and their block let go,
 * every object only the table still holds taken out (each type's objects
 * from the last), then the table emptied */
void Object016ae890::FUN_008193f0()
{
    FUN_00c89a10(D_5938c40->functions, "GetNumGameObject");
    FUN_00c89a10(D_5938c40->functions, "FindGameObject");
    held10.Array05943280<Ref00503fb0<Object016b9108>>::clear();
    ObjectsByType008192d0::Iterator it(types);
    while (ObjectsByType008192d0Entry *entry = it.next()) {
        Array05943280<Ref00503fb0<Object016b9108>> *objects = entry->value;
        for (int i = objects->size() - 1; i >= 0; --i)
            if (objects->at(i).get()->references == 1)
                FUN_00819d60(this, objects->at(i).get());
    }
    types.clear();
}

/* derived name: an object taken out of the table, a reference to it held
 * meanwhile: its int at +0x34 cleared, then, where its type has an entry
 * whose array holds it, the reference taken out of the array under the
 * array's lock (its order not kept); an entry without an array is removed.
 * The type's name is read once for the search and the bucket (r14d at
 * 0x819da1) and again for the removal (0x819ff2).
 * NONMATCHING: 993 bytes for 977, 151 of 246 instructions in the base's order, 236 of 239 aligned (round 2836S,
 * the mini). */
void FUN_00819d60(Object016ae890 *objects, Object016b9108 *object)
{
    Ref00503fb0<Object016b9108> held(object);
    GameObjectExt *gameObject = static_cast<GameObjectExt *>(object);
    gameObject->unknown34 = 0;
    const u32 hash = gameObject->type38.index;
    ObjectsByType008192d0Entry *entry =
        objects->types.NameTable<ObjectsByType008192d0Entry, 256>::find(hash);
    if (entry) {
        const int index = entry->value->indexOf(Ref00503fb0<Object016b9108>(object));
        if (index >= 0) {
            entry->value->lock.lock();
            entry->value->removeUnordered(index);
            entry->value->lock.unlock();
        }
        if (!entry->value)
            objects->types.remove(gameObject->type38.index, hash);
    }
}

/* derived name: an object put in the table under its Type: the name kept
 * at +0x38, the four words at +0x40 cleared and the int at +0x34 set; the
 * type's entry found, else made with an array of its own; then a reference
 * to the object appended under the array's lock.
 * NONMATCHING: 1023 bytes for 1023, 249 of 251 instructions in the base's order, 244 of 245 aligned (round 2836S,
 * the mini). */
void FUN_0081a530(Object016ae890 *objects, Object016b9108 *object)
{
    GameObjectExt *gameObject = static_cast<GameObjectExt *>(object);
    gameObject->type38 = gameObject->name;
    memset(&gameObject->place40, 0, sizeof(gameObject->place40));
    gameObject->unknown34 = 1;
    const u32 hash = gameObject->type38.index;
    RefArray0134f620<GameObjectExt> **slot = objects->types.findValue(hash);
    RefArray0134f620<GameObjectExt> *array;
    if (slot) {
        array = *slot;
    } else {
        slot = objects->types.insert(gameObject->name, hash);
        array = new RefArray0134f620<GameObjectExt>;
        *slot = array;
    }
    array->lock.lock();
    (*slot)->push(Ref00503fb0<Object016b9108>(object));
    (*slot)->lock.unlock();
}

void FUN_00c5a160(Object01343880 *object); /* derived name; leaf_00c5a160.cpp */

/* derived name: the distance between two floats, as leaf_00a67e40.cpp has it */
static inline float difference(float a, float b)
{
    return a - b > 0.0f ? a - b : b - a;
}

/* derived name: the frame of the table (slot 5 at 0x1333090 runs it): the
 * objects held since the last one put in the table, last first; then every
 * object of every type, last first: one only the table still holds with bit 1
 * of its flags set is taken out, one whose Type has changed is moved. An
 * object with a node, its int at +0x30 set and bit 0 of its flags clear has
 * its place compared with the one kept, and its time run: past AliveTime it
 * is taken out of its node.
 * NONMATCHING: 1007 bytes for 1007, 124 of 236 instructions in the base's order, 183 of 224 aligned (round 2836S,
 * the mini). */
void FUN_0081a140(Object016ae890 *objects)
{
    objects->held10.lock.lock();
    for (int i = objects->held10.size() - 1; i >= 0; --i) {
        FUN_0081a530(objects, objects->held10.at(i));
        objects->held10.removeUnordered(i);
    }
    objects->held10.lock.unlock();
    const float time = D_5938c40->unknown19c;
    ObjectsByType008192d0::Iterator it(objects->types);
    while (ObjectsByType008192d0Entry *entry = it.next()) {
        RefArray0134f620<GameObjectExt> *array = entry->value;
        for (int i = array->size() - 1; i >= 0; --i) {
            GameObjectExt *object = array->at(i);
            if (object->Object016b9108::references == 1 && (object->flags16 & 2)) {
                FUN_00819d60(objects, object);
            } else if (!(object->name == object->type38)) {
                FUN_00819d60(objects, object);
                FUN_0081a530(objects, object);
            }
            if (!(object->flags5c & 1) && object->node && object->unknown30) {
                const Object016b85e0 *node = object->node;
                const Float4A place(node->unknown120.x + node->unknown140.xyzw.x,
                                    node->unknown120.y + node->unknown140.xyzw.y,
                                    node->unknown120.z + node->unknown140.xyzw.z,
                                    node->unknown120.w);
                const bool still = difference(place.x, object->place40.x) < 1e-5f &&
                                   difference(place.y, object->place40.y) < 1e-5f &&
                                   difference(place.z, object->place40.z) < 1e-5f &&
                                   difference(place.w, object->place40.w) < 1e-5f;
                object->unknown3c = !still;
                object->place40 = place;
                if (object->aliveTime > 0.0f) {
                    object->aliveTimeCount += time;
                    if (object->aliveTimeCount > object->aliveTime)
                        FUN_00c5a160(object);
                }
            } else {
                object->unknown3c = 0;
                object->place40.w = 0.0f;
            }
        }
    }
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
        GameObjectExt *object = static_cast<GameObjectExt *>(objects->at(i).get());
        if (bySubType && !(object->name58 == subType))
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
                GameObjectExt *object = static_cast<GameObjectExt *>(objects->at(i).get());
                if ((count < 2 || object->name58 == subType) && object->unknown30)
                    ++found;
            }
        }
        pushInteger(state, found);
    }
    return 1;
}
