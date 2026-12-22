/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_component00469b70.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

/* FUN_00aa9b10 and the four script functions that call it (0xaabe40, 0xaac0d0, 0xaaf170,
 * 0xab06d0), all five in 0xaa9b10 to 0xab0a7b, kept in one unit: the callers know at the unit stage
 * that FUN_00aa9b10 keeps no pointer to their list, so the holder's links read for clear() are
 * reused for the call where no reallocation came between (FUN_00aac0d0, FUN_00aaf170; round 622D) */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: the list of names linked from the key, each name's object
 * of D_582a300's type appended to `found`: unless `all` is set only those
 * with bit 0 of their flags, and with `unknown` set none with bit 10 */
void FUN_00aa9b10(Links00aabe40 *links, Array05943280<Object016b9108 *> *found, unsigned key,
                  int unknown, int all)
{
    for (const Entry01347f20 *link = links->lists.buckets[key & 0xff]; link; link = link->next) {
        if (link->hash == key && link->name.index == key) {
            for (unsigned i = 0; i < link->value->size(); ++i) {
                Object00aabe40 *object = findNamed<Object00aabe40>(link->value->at(i), D_582a300);
                if (!object)
                    continue;
                if (!all && !(object->recognitionFlags & 1))
                    continue;
                if (unknown && (object->recognitionFlags & 0x400))
                    continue;
                found->push(object);
            }
            return;
        }
    }
}

/* derived name: a script C function: the object the holder its first
 * argument names links to under the name its second argument holds,
 * pushed when it is of D_582a300's type and either the third argument
 * reads as non-zero or bit 0 of its flags is set; 1 result, else 0 */
/* The third argument's int is copied out of the reader's slot before the lookup: the base loads it
 * between the walk's guard and its loop (`mov ecx, [rbp-0xa4]` at 0xaabfa3), which keeps the guard's and
 * the latch's exits apart (round 1864E). Written as a header inline returning the int (round 1866E):
 * 36/157 in the same mini; the inlined reader's allocas go to the top of the frame (its reader at
 * rbp-0x50, the base's at rbp-0x90; the int at rbp-0x94, the base's rbp-0xa4), the registers follow and
 * the walk's latch splits (`xor ebx, ebx` twice). */
int FUN_00aabe40(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    if (!name.index)
        return 0;
    int read = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8c570(&third, &read, 0);
    const int any = read;
    const Link00aabe40 *link = holder->links->find(name);
    if (!link)
        return 0;
    Object00aabe40 *target = findNamed<Object00aabe40>(link->value, D_582a300);
    if (!target || (!any && !(target->recognitionFlags & 1)))
        return 0;
    FUN_00c89360(state, target);
    return 1;
}

/* derived name: a script C function: the objects of the list the holder
 * its first argument names links from the name its second argument holds
 * (FUN_00aa9b10, its third and fourth arguments read as ints and handed
 * on), pushed as a list, a table from 1 sized to
 * the count (room for one when empty); 1 result, 0 for no holder or an
 * empty name */
int FUN_00aac0d0(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    if (!name.index)
        return 0;
    int unknown = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8c570(&third, &unknown, 0);
    int all = 0;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8c570(&fourth, &all, 0);
    Array01343a80<Object016b9108 *> objects;
    objects.clear(holder->links->objects.size());
    FUN_00aa9b10(holder->links, &objects, name.index, unknown, all);
    const unsigned count = objects.size();
    if (count) {
        FUN_00d91880(state, count, 0);
        for (unsigned i = 0; i < count; ++i) {
            pushInteger(state, i + 1);
            FUN_00c89360(state, objects.at(i));
            setTable(state);
        }
    } else {
        FUN_00d91880(state, 1, 0); /* an empty list made with room for one */
    }
    return 1;
}

/* derived name: a script C function: every object of the list the holder
 * its first argument names links from the name its second argument holds
 * (FUN_00aa9b10, all of them, none excluded) gets its int at +0xbc set to
 * 1; no results */
int FUN_00aaf170(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5829020)) {
        Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
        Name name;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c91140(&second, &name);
        if (name.index) {
            Array01343a80<Object016b9108 *> objects;
            objects.clear(holder->links->objects.size());
            FUN_00aa9b10(holder->links, &objects, name.index, 0, 1);
            for (unsigned i = 0; i < objects.size(); ++i)
                static_cast<Object00aabe40 *>(objects.at(i))->requestRemove = 1;
        }
    }
    return 0;
}

/* derived name: the name "Soldier" for FUN_00aaf3e0, made on first use as a
 * copy: its own static (0x582a8a8, guard 0x582a8a0), apart from
 * FUN_00ab06d0's at 0x582a8f8 below; read in the call after the holder's
 * links, which the base reads again after the list's reallocation and keeps
 * across the static's guard */
static inline const Name &heightSoldierName() /* derived name */
{
    static Name D_582a8a8("Soldier", false);
    return D_582a8a8;
}

/* derived name: a script C function: of the objects the holder its first
 * argument names links from the name "Soldier" (FUN_00aa9b10, none
 * excluded but those without bit 0), each whose height differs from the
 * holder's by more than the second argument has its name put in a list
 * (a table made at the first, from 1); 1 result when any was, else 0. Each
 * object is read from the list again for its name. */
int FUN_00aaf3e0(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    float range = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &range);
    Array01343a80<Object016b9108 *> objects;
    objects.clear(holder->links->objects.size());
    FUN_00aa9b10(holder->links, &objects, heightSoldierName().index, 0, 0);
    int found = 0;
    for (unsigned i = 0; i < objects.size(); ++i) {
        const float height = holder->y - static_cast<Object00aabe40 *>(objects.at(i))->pos.y;
        if ((height > 0.0f ? height : -height) > range) {
            if (found++ == 0)
                FUN_00d91880(state, 0, 0);
            pushInteger(state, found);
            const Name &name = static_cast<Object00aabe40 *>(objects.at(i))->sensorEntityName;
            FUN_013aacc0(state, name.string(), D_17ac870[name.index].length14);
            setTable(state);
        }
    }
    return found != 0;
}

/* derived name: the name "Soldier" for FUN_00aaf7a0, made on first use as a
 * copy: its own static (0x582a8b8, guard 0x582a8b0) */
static inline const Name &closeSoldierName() /* derived name */
{
    static Name D_582a8b8("Soldier", false);
    return D_582a8b8;
}

extern Type00503fb0 *D_57d35a8; /* derived name: the type of the world's first holder */

/* derived name: a script C function: of the objects the holder its first
 * argument names links from the name "Soldier" (FUN_00aa9b10, none
 * excluded but those without bit 0), each nearer to the world's first
 * holder (when of D_57d35a8's type) than the second argument and whose
 * height differs from that holder's by less than the third has its name
 * put in a list (a table made at the first, from 1); 1 result when any
 * was, else 0. Each object is read from the list again for its name. */
// NONMATCHING: 142/287 in the mini p9b10.sh (round 1466C, 1 mini compile): every block and every load,
// store and call in the base's order; left the registers only: the state in r14 for r12, the holder in r12
// for r14, the links in rbx for r15, and in the loop the index in r12d for ebx (its 0 set after the empty
// test, the base's before the call of FUN_00aa9b10, as FUN_00ab0250's residual) and the count in ecx for edx
int FUN_00aaf7a0(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    float range = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &range);
    float height = 0.0f;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &height);
    World057c9390 *world = D_57c9390->world38;
    if (world->count860 == 0)
        return 0;
    Holder00aabe40 *first = static_cast<Holder00aabe40 *>(kindOf(world->entries858[0], D_57d35a8));
    if (!first)
        return 0;
    Array01343a80<Object016b9108 *> objects;
    objects.clear(holder->links->objects.size());
    FUN_00aa9b10(holder->links, &objects, closeSoldierName().index, 0, 0);
    int found = 0;
    for (unsigned i = 0; i < objects.size(); ++i) {
        Object00aabe40 *other = static_cast<Object00aabe40 *>(objects.at(i));
        const float dx = other->pos.x - first->x;
        const float dy = other->pos.y - first->y;
        const float dz = other->pos.z - first->z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) < range) {
            const float rise = first->y - other->pos.y;
            if ((rise > 0.0f ? rise : -rise) < height) {
                if (found++ == 0)
                    FUN_00d91880(state, 0, 0);
                pushInteger(state, found);
                const Name &name = static_cast<Object00aabe40 *>(objects.at(i))->sensorEntityName;
                FUN_013aacc0(state, name.string(), D_17ac870[name.index].length14);
                setTable(state);
            }
        }
    }
    return found != 0;
}

/* derived name: the name "Soldier" for FUN_00ab0250, made on first use as a
 * copy: its own static (0x582a8e8, guard 0x582a8e0) */
static inline const Name &nearSoldierName() /* derived name */
{
    static Name D_582a8e8("Soldier", false);
    return D_582a8e8;
}

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

/* derived name: a script C function: of the objects the holder its first
 * argument names links from the name "Soldier" (FUN_00aa9b10, none
 * excluded but those without bit 0), each nearer to the holder than the
 * second argument whose node has a component of D_57d4a68's type with its
 * +0x47c clear has its name put in a list (a table made at the first, from
 * 1); 1 result when any was, else 0. Each object is read from the list
 * again for its name. */
// NONMATCHING: 1140 bytes for 1142 in the mini p9b10.sh (c1461; round 1461C, 2 compiles): only the zeros
// of the loop are placed otherwise: the base sets the index's 0 (`xor r12d, r12d`) before the call of
// FUN_00aa9b10 and the count's 0 in each of the two ways after its empty test (0xab048b, 0xab0664); this
// sets the index's after the test and one count 0 before it
int FUN_00ab0250(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    float range = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &range);
    Array01343a80<Object016b9108 *> objects;
    objects.clear(holder->links->objects.size());
    FUN_00aa9b10(holder->links, &objects, nearSoldierName().index, 0, 0);
    int found = 0;
    for (unsigned i = 0; i < objects.size(); ++i) {
        Object00aabe40 *other = static_cast<Object00aabe40 *>(objects.at(i));
        const float dx = other->pos.x - holder->x;
        const float dy = other->pos.y - holder->y;
        const float dz = other->pos.z - holder->z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) < range) {
            const Component00469b70 *component =
                static_cast<Component00469b70 *>(other->node28.get()->component(D_57d4a68));
            if (component && component->unknown47c == 0) {
                if (found++ == 0)
                    FUN_00d91880(state, 0, 0);
                pushInteger(state, found);
                const Name &name = static_cast<Object00aabe40 *>(objects.at(i))->sensorEntityName;
                FUN_013aacc0(state, name.string(), D_17ac870[name.index].length14);
                setTable(state);
            }
        }
    }
    return found != 0;
}

/* derived name: the name "Soldier", made on first use as a copy (the
 * static at 0x582a8f8); read in FUN_00ab06d0's call after the holder's
 * links, which the base keeps across the static's guard */
static inline const Name &soldierName()
{
    static Name D_582a8f8("Soldier", false);
    return D_582a8f8;
}

/* derived name: a script C function: of the objects the holder its first
 * argument names links from the name "Soldier" (FUN_00aa9b10, none
 * excluded but those without bit 0), the nearest one's name pushed as a
 * string (the distance by one Newton step over the hardware's estimate);
 * 1 result, 0 for no holder or none found */
// NONMATCHING: 928 bytes for 940 in a mini with func_00503fb0.cpp, leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp and
// the argument readers' units (c1430/p9b10.sh; round 1430C): the distance is now sqrtf (cookbook 3380: the
// base's estimate, step and zero mask, its constants in the base's order); left the registers: the state
// spilled to [rbp-0x88] at the object's check here, in the base just before the static's guard, and the
// links, the string and the counters in other registers from there (r15/rbx/r14 against rbx/r15/r14)
int FUN_00ab06d0(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    Array01343a80<Object016b9108 *> objects;
    objects.clear(holder->links->objects.size());
    FUN_00aa9b10(holder->links, &objects, soldierName().index, 0, 0);
    Name nearest;
    float best = 3.4028235e38f;
    for (unsigned i = 0; i < objects.size(); ++i) {
        Object00aabe40 *other = static_cast<Object00aabe40 *>(objects.at(i));
        const float dx = other->pos.x - holder->x;
        const float dy = other->pos.y - holder->y;
        const float dz = other->pos.z - holder->z;
        const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance < best) {
            best = distance;
            nearest = other->sensorEntityName;
        }
    }
    if (!nearest.index)
        return 0;
    FUN_013aacc0(state, nearest.string(), D_17ac870[nearest.index].length14);
    return 1;
}
