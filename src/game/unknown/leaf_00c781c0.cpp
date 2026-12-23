/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_float2.h"
#include "tlg_game_log.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016baa48.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_particleswing.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_record00c71690.h"

/* derived name: a file's bytes as loaded, unless they are (leaf_00d44b30.cpp) */
void FUN_00d44b30(const char *name, const char *extension, FileData00d44b30 *data);

/* derived name: asked for the name an object's name is looked up under, when
 * it is set (FUN_001bd010 stores FUN_002034c0 in it; the second argument is
 * 0 at 0xc787ed and 0xc78ad3) */
extern Name (*D_593a588)(const Name &name, int unknown);

/* derived name: a property's value in the object whose name an object keeps
 * at +0x10, of the same type; null for none and for the object itself
 * (0xc78236, 0xc7847d, 0xc78f9d; FUN_00c6ee20, 0xc6eece). The offset is
 * read once the other object is found (0xc79048) */
static inline const char *originalValue(const Object016b9108 *object,
                                        const Property00e78f90 *property)
{
    if (!object->name10.index)
        return 0;
    void *original;
    findObjectOf(object->name10, object->type, original);
    if (!original || original == object)
        return 0;
    return static_cast<const char *>(original) + property->offset;
}

/* derived name: the object of a name's entry when this thread may use it,
 * else null: usableNamed()'s two flags (0xc78359, 0xc786e6) */
static inline Object016b9108 *usableOf(const NameTableEntry017ac870 &entry)
{
    Object016b9108 *object = static_cast<Object016b9108 *>(entry.record18);
    return object && ((object->flags16 & 4) || threadMayUse()) ? object : 0;
}

/* derived name: the name an object's name is looked up under, when something
 * is set that knows one: zero when it answers the empty name (0xc787bf,
 * 0xc78ab0; FUN_00c74fd0 at 0xc76649 asks so as well) */
static inline int resolveName(Name &name)
{
    if (D_593a588) {
        name = D_593a588(name, 0);
        if (!name.index)
            return 0;
    }
    return 1;
}

/* derived name: a place that waits for the object of a name put before the
 * name's others in the record's table (0xc7890a, 0xc78ebb; FUN_00c74fd0 at
 * 0xc766f9), with the property's bit 17 (`shr r12d, 0x11; and r12b, 1` at
 * 0xc78929) */
static inline void addPlace(Record00c71690 *record, const Name &name, void *data, int plain)
{
    Place00c781c0 *place = new Place00c781c0;
    place->data = data;
    place->next = 0;
    place->unknown10 = plain;
    if (Entry00c7abc0 *entry = record->places.find(name.index))
        place->next = entry->value;
    record->places.set(name, name.index, place);
}

/* derived name: a value read from the file's bytes, which are not aligned,
 * and stored unless it is passed over; the bytes after it, worked out before
 * the choice (0xc78b97, 0xc78bc7, 0xc78bf7); a value of 16 or 64 bytes is
 * copied through memory (0xc78c1d, 0xc78c4a) */
template <class T> static inline const char *readValue(const char *data, void *value, int skip)
{
    T read;
    memcpy(&read, data, sizeof(read));
    data += sizeof(read);
    if (!skip)
        *static_cast<T *>(value) = read;
    return data;
}

/* FUN_00c781c0: one property of an object read from the bytes of a binary
 * object file (FUN_00c74fd0): names as places in the record's first list,
 * an object as the places of its type's name and its own. A property with
 * the flag 0x40 is copied from the object this one was made from. With
 * `referencesOnly` set only the objects referred to are looked at, with
 * `skip` set a value is passed over; the bytes after the value are handed
 * back */
// NONMATCHING: 4,858 bytes of 5,097, 816 instructions aligned (round 2312E): `name` reaches the base
// as its index (0xc781d4), which needs FUN_00c74fd0 written; 0x593a588's function is called by address
// until FUN_001bd010 stores it; the table's test stands before referencesOnly's in the base (0xc78205);
// the first question's flag is tested the other way round (0xc783a3); the two switches' cases stand in
// another order (0xc78baa, 0xc793a7)
const char *FUN_00c781c0(Record00c71690 *record, const char *data, const Property00e78f90 *property,
                         Object016b9108 *object, Name name, int referencesOnly,
                         int skip) /* derived name */
{
    if (property->kind == 12) {
        /* a place in the list, read again behind `found`'s test (0xc78a12) */
        const Name *target = record->names0.array.begin() + reinterpret_cast<const int *>(data)[1];
        data += 2 * sizeof(int);
        Object016b9108 *found = 0;
        if (target->index) {
            /* the entry is worked out once (`shl r13, 5` at 0xc78338) */
            const NameTableEntry017ac870 &entry = D_17ac870[target->index];
            if ((property->unknown4 & 0x51) == 0x51)
                found = usableOf(entry);
            if (found) {
                List00c71690<Name> &names = record->namesE0;
                if (u32(names.next) < names.array.size())
                    names.array.at(names.next) = *target;
                else
                    names.next = names.array.add(*target);
                ++names.next;
                if (*reinterpret_cast<Object016b9108 **>(reinterpret_cast<char *>(object) +
                                                         property->offset) == found)
                    return data;
            } else {
                found = usableOf(entry);
                if (!(property->unknown4 & 4) && !(property->unknown17 & 1)) {
                    Name key(Name::intern(target->string()));
                    if (resolveName(key))
                        addPlace(record, key, reinterpret_cast<char *>(object) + property->offset,
                                 property->unknown17 & 1);
                }
            }
        }
        if (referencesOnly)
            return data;
        char *value = reinterpret_cast<char *>(object) + property->offset;
        if (!found && target->index && ((property->unknown4 & 4) || (property->unknown17 & 1)) &&
            !(property->unknown4 & 0x40)) {
            Name key(Name::intern(target->string()));
            if (resolveName(key))
                addPlace(record, key, value, property->unknown17 & 1);
        }
        const char *from = 0;
        if (property->unknown4 & 0x40)
            from = originalValue(object, property);
        if (property->unknown17 & 1) {
            Object016b9108 **held = reinterpret_cast<Object016b9108 **>(value);
            if (from) {
                *held = *reinterpret_cast<Object016b9108 *const *>(from);
            } else {
                if (*held && (*held)->isKindOf(D_598a9f0) && D_5949950[3] == property->name14)
                    return data;
                *held = found ? kindOf(found, D_5945a38->type(property->className)) : 0;
            }
        } else {
            Ref00503fb0<Object016b9108> *held =
                reinterpret_cast<Ref00503fb0<Object016b9108> *>(value);
            if (from) {
                *held = *reinterpret_cast<const Ref00503fb0<Object016b9108> *>(from);
            } else {
                if (held->get() && held->get()->isKindOf(D_598a9f0) &&
                    D_5949950[3] == property->name14)
                    return data;
                held->set(found ? kindOf(found, D_5945a38->type(property->className)) : 0);
            }
        }
    } else if (property->kind == 14) {
        const Enumeration00e78f90 *records = property->enumeration;
        if (!records || referencesOnly || records->kind != 2)
            return data;
        char *value = reinterpret_cast<char *>(object) + property->offset;
        const char *from = 0;
        if (property->unknown4 & 0x40)
            from = originalValue(object, property);
        if (!skip) {
            *reinterpret_cast<u64 *>(value) = *reinterpret_cast<const u64 *>(data);
            data += sizeof(u64);
            if (from)
                memcpy(value, from, records->size);
        } else {
            data += sizeof(u64);
        }
    } else {
        if (referencesOnly)
            return data;
        char *value = reinterpret_cast<char *>(object) + property->offset;
        const char *from = 0;
        if (property->unknown4 & 0x40)
            from = originalValue(object, property);
        const Array01343a80<Name> &names = record->names0.array;
        const int *place = reinterpret_cast<const int *>(data);
        if (from) {
            switch (property->kind) {
            case 0:
                *reinterpret_cast<int *>(value) = *reinterpret_cast<const int *>(from);
                data += sizeof(int);
                break;
            case 1:
                *reinterpret_cast<u32 *>(value) = *reinterpret_cast<const u32 *>(from);
                data += sizeof(u32);
                break;
            case 2:
                *reinterpret_cast<s64 *>(value) = *reinterpret_cast<const s64 *>(from);
                data += sizeof(s64);
                break;
            case 3:
                *reinterpret_cast<u64 *>(value) = *reinterpret_cast<const u64 *>(from);
                data += sizeof(u64);
                break;
            case 4:
                *reinterpret_cast<float *>(value) = *reinterpret_cast<const float *>(from);
                data += sizeof(float);
                break;
            case 5:
                *reinterpret_cast<Float2 *>(value) = *reinterpret_cast<const Float2Data *>(from);
                data += sizeof(Float2);
                break;
            case 6:
                *reinterpret_cast<Float3 *>(value) = *reinterpret_cast<const Float3 *>(from);
                data += sizeof(Float3);
                break;
            case 7:
                *reinterpret_cast<FieldVector *>(value) =
                    *reinterpret_cast<const FieldVector *>(from);
                data += sizeof(FieldVector);
                break;
            case 8:
                *reinterpret_cast<Matrix01343890 *>(value) =
                    *reinterpret_cast<const Matrix01343890 *>(from);
                data += sizeof(Matrix01343890);
                break;
            case 9:
                *reinterpret_cast<double *>(value) = *reinterpret_cast<const double *>(from);
                data += sizeof(double);
                break;
            case 10:
                *reinterpret_cast<Name *>(value) = *reinterpret_cast<const Name *>(from);
                data += sizeof(int);
                break;
            case 13:
                *reinterpret_cast<Name *>(value) = *reinterpret_cast<const Name *>(from);
                FUN_00cb58b0(D_5938c40->modules, reinterpret_cast<const Name *>(from)->string(), 0);
                data += sizeof(int);
                break;
            default:
                break;
            }
        } else {
            switch (property->kind) {
            case 0:
                if (property->enumeration) {
                    if (property->enumeration->kind == 0) {
                        const int number =
                            static_cast<const ValueNames00c8c570 *>(property->enumeration)
                                ->find(names.at(*place).string());
                        data += sizeof(int);
                        if (!skip)
                            *reinterpret_cast<int *>(value) = number;
                    }
                } else {
                    data = readValue<int>(data, value, skip);
                }
                break;
            case 1:
                if (const Object016c7020 *flags =
                        static_cast<const Object016c7020 *>(property->enumeration)) {
                    const u32 bits = flags->bits(names.at(*place).string());
                    data += sizeof(int);
                    if (!skip) {
                        u32 &word = *reinterpret_cast<u32 *>(value);
                        word = (word & ~flags->mask) | bits;
                    }
                } else {
                    data = readValue<u32>(data, value, skip);
                }
                break;
            case 2:
                data = readValue<s64>(data, value, skip);
                break;
            case 3:
                data = readValue<u64>(data, value, skip);
                break;
            case 4:
                data = readValue<float>(data, value, skip);
                break;
            case 5:
                data = readValue<Float2>(data, value, skip);
                break;
            case 6:
                data = readValue<Float3>(data, value, skip);
                break;
            case 7:
                data = readValue<FieldVector>(data, value, skip);
                break;
            case 8:
                data = readValue<Matrix01343890>(data, value, skip);
                break;
            case 9:
                data = readValue<double>(data, value, skip);
                break;
            case 10:
                data += sizeof(int);
                if (!skip)
                    *reinterpret_cast<Name *>(value) = names.at(*place);
                break;
            case 11:
                if (!skip && !(D_5938c40->unknown38->streamBuffer.get()->name == name))
                    FUN_00d44b30(name.string(), property->name14.string(),
                                 reinterpret_cast<FileData00d44b30 *>(value));
                break;
            case 13:
                if (!skip) {
                    *reinterpret_cast<Name *>(value) = names.at(*place);
                    FUN_00cb58b0(D_5938c40->modules, names.at(*place).string(), 0);
                    data += sizeof(int);
                }
                break;
            default:
                FUN_00c831d0(0, "error %s", property->name14.string());
                break;
            }
        }
    }
    object->flags |= property->unknown8;
    return data;
}
