/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <xmmintrin.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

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
    for (const ListLink00aa9b10 *link = links->listBuckets[key & 0xff]; link; link = link->next) {
        if (link->hash == key && link->key == key) {
            for (unsigned i = 0; i < link->targets->size(); ++i) {
                Object00aabe40 *object = findNamed<Object00aabe40>(link->targets->at(i), D_582a300);
                if (!object)
                    continue;
                if (!all && !(object->unknownac & 1))
                    continue;
                if (unknown && (object->unknownac & 0x400))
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
// NONMATCHING: 69/153 (round 618D): the base rotates the bucket walk (a guard, then the loop) and loads the
// third argument's int in its preheader; here the walk is not rotated and the int is read after it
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
    int any = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8c570(&third, &any, 0);
    const Link00aabe40 *link = holder->links->find(name);
    if (!link)
        return 0;
    Object00aabe40 *target = findNamed<Object00aabe40>(link->target, D_582a300);
    if (!target || (!any && !(target->unknownac & 1)))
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
    objects.clear(holder->links->unknowna8);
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
            objects.clear(holder->links->unknowna8);
            FUN_00aa9b10(holder->links, &objects, name.index, 0, 1);
            for (unsigned i = 0; i < objects.size(); ++i)
                static_cast<Object00aabe40 *>(objects.at(i))->unknownbc = 1;
        }
    }
    return 0;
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
// NONMATCHING: 46 of 230 instructions against 234, 920 bytes against 940 (round 622D; 77 of 227 before): the
// holder's links are now the base's (read before the static's guard, kept across it, read again only after a
// reallocation: `soldierName()` in the call's arguments); left: the square put in a vector (`vmovss` zeroing, where
// the base hands rsqrtss the register as it is), the guard's __dso_handle a GOT load where the base has `lea`,
// and the registers that follow (the links in rbx here, r15 in the base)
int FUN_00ab06d0(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    Array01343a80<Object016b9108 *> objects;
    objects.clear(holder->links->unknowna8);
    FUN_00aa9b10(holder->links, &objects, soldierName().index, 0, 0);
    Name nearest;
    float best = 3.4028235e38f;
    for (unsigned i = 0; i < objects.size(); ++i) {
        Object00aabe40 *other = static_cast<Object00aabe40 *>(objects.at(i));
        const float dx = other->x - holder->x;
        const float dy = other->y - holder->y;
        const float dz = other->z - holder->z;
        /* the length as the vector code takes it: one Newton step over the
         * estimate of the reciprocal square root, times the square, masked
         * to 0 where the square is 0 (`vcmpeqss; vandnps`, no branch) */
        const __m128 lengthSquared = _mm_set_ss(dx * dx + dy * dy + dz * dz);
        const __m128 estimate = _mm_rsqrt_ss(lengthSquared);
        const __m128 refined =
            _mm_mul_ss(_mm_add_ss(_mm_mul_ss(estimate, _mm_mul_ss(estimate, lengthSquared)),
                                  _mm_set_ss(-3.0f)),
                       _mm_mul_ss(_mm_mul_ss(estimate, _mm_set_ss(-0.5f)), lengthSquared));
        const float distance =
            _mm_cvtss_f32(_mm_andnot_ps(_mm_cmpeq_ss(lengthSquared, _mm_setzero_ps()), refined));
        if (distance < best) {
            best = distance;
            nearest = other->name38;
        }
    }
    if (!nearest.index)
        return 0;
    FUN_013aacc0(state, nearest.string(), D_17ac870[nearest.index].length14);
    return 1;
}
