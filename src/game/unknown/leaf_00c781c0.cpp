/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_filevalues00c74fd0.h"
#include "tlg_game_float2.h"
#include "tlg_game_log.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ba468.h"
#include "tlg_game_object016baa48.h"
#include "tlg_game_object016bda38.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_particleswing.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_record00c71690.h"
#include "tlg_game_source00d0cf80.h"
#include "tlg_math.h"

/* derived name: a file's bytes as loaded, unless they are (leaf_00d44b30.cpp) */
void FUN_00d44b30(const char *name, const char *extension, FileData00d44b30 *data);

/* derived name: the string table's hash of a text (leaf_013aa820.cpp) */
u32 FUN_013aa820(const char *text, u32 length);

/* derived names: the object of an entry found in the record and put in the
 * reference (leaf_00d43f90.cpp) */
int FUN_00d43f90(Member05938c40_38 *record, Ref00503fb0<Object016b9108> *reference,
                 const Name &entry, int mode);

/* derived name: whether an object there is may be read again as of a type's
 * name and under the file's own (0xc7a330, not written) */
int FUN_00c7a330(Object016b9108 *object, const Name &typeName, const Name &name);

/* derived name: the places that wait in the record's table given their
 * objects (0xc72290, not written; called with 1, then with 0) */
void FUN_00c72290(Record00c71690 *record, int first);

void FUN_00c57940(Object016b85e0 *self, int value); /* derived name */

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

/* one property of an object read (below) */
static const char *FUN_00c781c0(Record00c71690 *record, const char *data,
                                const Property00e78f90 *property, Object016b9108 *object, Name name,
                                int referencesOnly, int skip); /* derived name */

/* derived name: a list of names read: their number, then each name's length
 * and its characters (0xc750fb, 0xc752b9, 0xc7576f; writeObjects() of
 * leaf_00c71690.cpp writes them) */
static inline void readNames(Array01343a80<Name> &names, const char *data)
{
    const u32 count = *reinterpret_cast<const u32 *>(data);
    data += sizeof(count);
    names.setSize(count);
    for (u32 i = 0; i < count; ++i) {
        const u32 length = *reinterpret_cast<const u32 *>(data);
        const char *text = data + sizeof(length);
        names.at(i) = Name(FUN_013baad0(text, FUN_013aa820(text, length), length, 0));
        data += length + u32(sizeof(length));
    }
}

/* derived name: the first list read and the name of the file's first object
 * taken from it. The base forms the address of name118 again for
 * FUN_00c7a330 (0xc75af0) and never keeps the one assigned through
 * (0xc7524f to 0xc7529f). A function of its own: inferred from that one
 * place, no second user shows it */
static inline void readFirstNames(Record00c71690 *record, const char *data, int name)
{
    readNames(record->names0.array, data);
    record->name118 = record->names0.array.at(name);
}

/* derived names: an object as the file holds it: the places of three names in
 * the first list, the type's, its own and that of the object it was made
 * from (0xc75b09, 0xc75b3a, 0xc75b3e); its members follow, the first one's
 * place formed with the three, ahead of the type's look-up (0xc75b42) */
struct FileObject00c74fd0 {
    int typeName;     /* +0x0 */
    int name;         /* +0x4 */
    int originalName; /* +0x8 */
};

/* derived names: a member of it: the place of the property's name, -1 behind
 * the last one, and the size of the member's bytes, which follow (0xc77c4d) */
struct FileMember00c74fd0 {
    int place; /* +0x0 */
    u32 size;  /* +0x4 */
};

/* derived names: a member that is an array: its elements follow the count
 * (the count read at +0x8 and the elements at +0xc of the member in every arm
 * of the reader: 0xc76447, 0xc760f8 and 0xc760fc, 0xc77a8c and 0xc77a92) */
struct FileArray00c74fd0 : FileMember00c74fd0 {
    u32 count; /* +0x8 */
};

/* derived name: an array taken from the original's, the file's passed over
 * (0xc7628a, 0xc7777b to 0xc779d0) */
template <class T>
static inline const char *copyValues(const FileArray00c74fd0 *array, void *value, const void *from)
{
    static_cast<Array01343a80<T> *>(value)->assignOwned(
        *static_cast<const Array01343a80<T> *>(from));
    return reinterpret_cast<const char *>(array + 1) + array->count * u32(sizeof(T));
}

/* derived name: whether an array that is read lost an object it held which
 * no file holds: one that is not written or whose type is not (the flags 1:
 * isWritable() of leaf_00c71690.cpp) and that is not in it again (0xc768ed
 * to 0xc769c8, 0xc76aa8 to 0xc76b8b) */
static inline bool isLost(const Array01343a80<Ref00503fb0<Object016b9108>> &objects,
                          Object016b9108 *object)
{
    if (!object || (!(object->flags16 & 1) && object->type && !(object->type->flags & 1)))
        return false;
    const Ref00503fb0<Object016b9108> held(object);
    return objects.lacks(held);
}

/* derived name: an array property read, or taken from the object this one
 * was made from (0xc75e9c to 0xc77c22). An array of records is read as the
 * bytes each is made of; those of an array taken from the original are copied
 * to no place (`xor edi, edi` at 0xc75ff3). An array of objects is read as
 * places of names (a type's and an object's for each), the waiting ones
 * entered in the record; the objects it held that no file holds are kept
 * behind them. One function with one end, as FUN_00c781c0 is for one value:
 * the base leaves the scope of `old` two ways (the flag of 0xc76c89 and
 * 0xc764b6, tested at 0xc76dab), and every other arm hands its result on
 * through the end's own register (0xc76421, 0xc77332, 0xc77763). No inline
 * function: the link inlines it (config/inlined.base.txt). The product of
 * the records' loop stands in front of it (0xc76383), as in a loop that went
 * through the loop passes twice, in this function and in the link. It is
 * handed the member's place in the file as bytes: the records' end is that
 * place, the product and 12 in one sum behind the loop (0xc76008, 0xc763c4),
 * where a pointer to the member's record is stepped by 12 in front of it. The
 * bytes behind the member's size are handed over beside it, as they are to
 * FUN_00c781c0: every arm reads the count at the place + 8 (0xc76447,
 * 0xc76dc3, 0xc77146) though that address stands in a register of its own
 * (0xc77c4d), from which the end is formed (0xc7732d, 0xc77537) */
const char *readArray(Record00c71690 *record, const char *position, const char *data,
                      const Property00e78f90 &property, Object016b9108 *object)
{
    const FileArray00c74fd0 *array = reinterpret_cast<const FileArray00c74fd0 *>(position);
    /* the records' kind is tested first in the base (0xc75eb9, 0xc76012): two
     * tests are made in the order of their values, 12 and 14, unless the
     * first one's block is the next one in the text */
    if (property.kind == 12) {
        Array01343a80<Ref00503fb0<Object016b9108>> &objects =
            *reinterpret_cast<Array01343a80<Ref00503fb0<Object016b9108>> *>(
                reinterpret_cast<char *>(object) + property.offset);
        const char *from = 0;
        if (property.bits.unknown4 & 0x40)
            from = originalValue(object, &property);
        const Array01343a80<Ref00503fb0<Object016b9108>> old(objects);
        const u32 count = array->count;
        data = reinterpret_cast<const char *>(array + 1);
        if (!count)
            return data;
        if (from) {
            objects = *reinterpret_cast<const Array01343a80<Ref00503fb0<Object016b9108>> *>(from);
            for (u32 i = 0; i < count; ++i)
                data += 2 * sizeof(int);
        } else {
            objects.setSize(count);
            for (u32 i = 0; i < count; ++i) {
                const Name &target =
                    record->names0.array.at(reinterpret_cast<const int *>(data)[1]);
                Object016b9108 *found = usableNamed(target);
                if (found) {
                    found = kindOf(found, D_5945a38->type(property.className));
                } else {
                    void *place = &objects.at(i);
                    const int plain = property.bits.unknown17 & 1;
                    Name key(Name::intern(target.string()));
                    if (resolveName(key))
                        addPlace(record, key, place, plain);
                }
                data += 2 * sizeof(int);
                objects.at(i).set(found);
            }
        }
        const u32 held = old.size();
        u32 lost = 0;
        for (u32 i = 0; i < held; ++i)
            lost += isLost(objects, old.at(i).get());
        if (lost) {
            const u32 first = objects.size();
            objects.extendOwned(first + lost);
            u32 next = 0;
            for (u32 i = 0; i < held; ++i) {
                Object016b9108 *kept = old.at(i).get();
                if (isLost(objects, kept)) {
                    objects.at(first + next).set(kept);
                    ++next;
                }
            }
        }
        object->flags |= property.unknown8;
    } else if (property.kind == 14) {
        Source00d0cf80 *records = static_cast<Source00d0cf80 *>(property.enumeration);
        if (!records || records->kind != 2)
            return data;
        char *value = reinterpret_cast<char *>(object) + property.offset;
        const u32 size = records->size;
        const char *from = 0;
        if (property.bits.unknown4 & 0x40)
            from = originalValue(object, &property);
        if (from) {
            records->assign(value, from);
            const u32 count = array->count;
            data = reinterpret_cast<const char *>(array + 1);
            for (u32 i = 0; i < count; ++i) {
                if (size)
                    memcpy(0, data, size);
                data += size;
            }
        } else {
            const u32 count = array->count;
            data = reinterpret_cast<const char *>(array + 1);
            records->resize(value, count);
            for (u32 i = 0; i < count; ++i) {
                void *to = const_cast<void *>(records->record(value, i));
                if (size)
                    memcpy(to, data, size);
                data += size;
            }
        }
        object->flags |= property.unknown8;
    } else {
        char *value = reinterpret_cast<char *>(object) + property.offset;
        const char *from = 0;
        if (property.bits.unknown4 & 0x40)
            from = originalValue(object, &property);
        if (from) {
            switch (property.kind) {
            case 0:
                data = copyValues<int>(array, value, from);
                break;
            case 1:
                data = copyValues<u32>(array, value, from);
                break;
            case 2:
                data = copyValues<s64>(array, value, from);
                break;
            case 3:
                data = copyValues<u64>(array, value, from);
                break;
            case 4:
                data = copyValues<float>(array, value, from);
                break;
            case 5:
                data = copyValues<Float2>(array, value, from);
                break;
            case 6:
                data = copyValues<Float3>(array, value, from);
                break;
            case 7:
                data = copyValues<FieldVector>(array, value, from);
                break;
            case 8:
                data = copyValues<FieldMatrix>(array, value, from);
                break;
            case 9:
                data = copyValues<Value0134a530Data>(array, value, from);
                break;
            case 10: {
                *reinterpret_cast<Array01343a80<Name> *>(value) =
                    *reinterpret_cast<const Array01343a80<Name> *>(from);
                const u32 count = array->count;
                data = reinterpret_cast<const char *>(array + 1) + count * u32(sizeof(int));
                break;
            }
            }
        } else {
            switch (property.kind) {
            case 0:
                data = readValues<int, int>(array->count, data, value);
                break;
            case 1:
                data = readValues<u32, u32>(array->count, data, value);
                break;
            case 2:
                data = readValues<s64, s64>(array->count, data, value);
                break;
            case 3:
                data = readValues<u64, u64>(array->count, data, value);
                break;
            case 4:
                data = readValues<float, float>(array->count, data, value);
                break;
            case 5:
                data = readValues<Float2, Float2Data>(array->count, data, value);
                break;
            case 6:
                data = readValues<Float3, Float3Data>(array->count, data, value);
                break;
            case 7:
                data = readAlignedValues<FieldVector>(array->count, data, value);
                break;
            case 8:
                data = readAlignedValues<FieldMatrix>(array->count, data, value);
                break;
            case 9:
                data = readValues<Value0134a530Data, Value0134a530Data>(array->count, data, value);
                break;
            case 10:
                data = readNameValues(record, array->count, data, value);
                break;
            default:
                FUN_00c831d0(0, "error %s", property.name14.string());
                break;
            }
        }
    }
    return data;
}

/* derived name: the listeners of the types of some of the record's objects
 * told that they are read, each once, the file's own object left out
 * (0xc77ec4 to 0xc77f44, 0xc77f51 to 0xc77fd0) */
static inline void tellRead(Record00c71690 *record, u32 first, u32 last)
{
    /* asked once, ahead of the loop: the pointer is read before the range is
     * tested (0xc77ece), and both tests leave for one place (0xc77ed8, 0xc77ee2) */
    if (D_5938c40->unknown1f8)
        return;
    for (u32 i = first; i < last; ++i) {
        Object016b9108 *object = record->objectsC0.array.at(i).get();
        if (object && record->object != object && !record->unknown540 && !(object->flags16 & 8)) {
            if (TypeListener00cbc5a0 *listener = object->type->listener)
                listener->slot1(object);
            object->flags16 |= 8;
        }
    }
}

/* derived name: a geometry's buffers purged but for the array's from 28 on:
 * each marked first (0xc780e1 to 0xc78149) */
static inline void purgeGeometry(Object00b8a230 *geometry)
{
    if (geometry->unknown48)
        geometry->unknown48->unknown80 |= 1;
    if (geometry->unknown50)
        geometry->unknown50->unknown80 |= 1;
    if (geometry->unknown58)
        geometry->unknown58->unknown80 |= 1;
    for (u32 i = 0; i < geometry->unknown60.size(); ++i) {
        /* as FUN_0081b900 does over the same list (0x81b952 to 0x81b992): the
         * value without the mark first, the marked one for the first 28, one
         * store (0xc78127 to 0xc7813b) */
        if (Object016baa48 *buffer = geometry->unknown60.at(i)) {
            u32 flags = buffer->unknown80 & ~1u;
            if (i < 28)
                flags = buffer->unknown80 | 1;
            buffer->unknown80 = flags;
        }
    }
    FUN_00c6a1a0(geometry);
}

/* derived name: the object a name of the second list names put among the
 * record's objects: looked up under the registry's lock, else loaded. A
 * function of one name: the reference is read before the lock is given back
 * (0xc75555), where in the loop's own body it is read behind it. It is handed
 * the list: its address is formed once, ahead of the room made for the names,
 * and kept over the loop (0xc7542a), as at the third list's (0xc758e5) */
static inline void addNamed(List00c71690<Ref00503fb0<Object016b9108>> *objects, const Name &name)
{
    D_5945a38->lock201028.lock();
    const Ref00503fb0<Object016b9108> found(name);
    D_5945a38->lock201028.unlock();
    if (found.get()) {
        FUN_00c7aac0(objects, found);
    } else {
        Ref00503fb0<Object016b9108> loaded;
        FUN_00d43f90(D_5938c40->unknown38, &loaded, name, 0);
        FUN_00c7aac0(objects, loaded);
    }
}

/* FUN_00c74fd0: an object read back from the bytes of a binary object file:
 * the lists of names, the objects the second and the third list name, then
 * each object of the file: found under its name or made, its properties read
 * (an object the reader is at already has its references read alone), and
 * the types' listeners told. The scene's root lets go of the geometry data
 * it has no more use for */
// NONMATCHING: 12,926 bytes of 12,778, 2,604 of 2,968 instructions aligned (registers masked, round 2348E)
int FUN_00c74fd0(Record00c71690 *record, const void *data, u32 size, Object016b9108 **object)
{
    record->clear();
    if (!data || !size)
        return 0;
    const ObjectFileHead00c747e0 *head = static_cast<const ObjectFileHead00c747e0 *>(data);
    const char *bytes = static_cast<const char *>(data);
    const u32 objects = head->objects;
    const u32 names0 = head->names0;
    const u32 names20 = head->names20;
    const u32 names40 = head->names40;
    const u32 count = head->count;
    if (!count)
        return 0;
    if (head->unfinished) {
        record->clear();
        return 0;
    }
    const u32 referred = head->referred;
    const int name = head->name;
    record->objectsC0.array.setSize(count - 1);
    readFirstNames(record, bytes + names0, name);
    if (names20 < size) {
        readNames(record->names20.array, bytes + names20);
        const u32 named = record->names20.array.size();
        if (named) {
            record->objects60.array.reserveOwned(record->objects60.array.size() + named);
            for (u32 i = 0; i < named; ++i) {
                const Name each(record->names20.array.at(i));
                if (each.index)
                    addNamed(&record->objects60, each);
            }
        }
    }
    if (names40 < size) {
        readNames(record->names40.array, bytes + names40);
        const u32 named = record->names40.array.size();
        if (named) {
            record->objects60.array.reserveOwned(record->objects60.array.size() + named);
            for (u32 i = 0; i < named; ++i) {
                const Name each(record->names40.array.at(i));
                if (each.index && !usableNamed(each)) {
                    Ref00503fb0<Object016b9108> loaded;
                    FUN_00d43f90(D_5938c40->unknown38, &loaded, each, 0);
                    FUN_00c7aac0(&record->objects60, loaded);
                }
            }
        }
    }
    const FileObject00c74fd0 *file = reinterpret_cast<const FileObject00c74fd0 *>(bytes + objects);
    for (u32 i = 0; i < count; ++i) {
        const Name &typeName = record->names0.array.at(file->typeName);
        const Name &objectName = record->names0.array.at(file->name);
        const Name &originalName = record->names0.array.at(file->originalName);
        const FileMember00c74fd0 *member = reinterpret_cast<const FileMember00c74fd0 *>(file + 1);
        if (!D_5945a38->type(typeName)) {
            record->clear();
            return 0;
        }
        int referencesOnly = 0;
        int skip = 0;
        const Type00503fb0 *type;
        Object016b9108 *each = usableNamed(objectName);
        if (each) {
            if ((each->flags16 & 8) && (each->type->flags & 8)) {
                referencesOnly = 1;
            } else if (!FUN_00c7a330(each, typeName, record->name118)) {
                record->clear();
                return 0;
            }
            type = each->type;
            skip = record->namesE0.array.indexOf(each->name) != -1;
        } else {
            each = D_5945a38->newObject(typeName, objectName);
            if (!each) {
                record->clear();
                return 0;
            }
            if (!(each->type->flags & 0x10))
                each->name10 = originalName;
            type = each->type;
        }
        const u32 *end = reinterpret_cast<const u32 *>(member);
        bool ended = false;
        if (type) {
            for (;;) {
                const int place = member->place;
                end = &member->size;
                if (place == -1)
                    break;
                const char *data = reinterpret_cast<const char *>(member + 1);
                const u32 length = member->size;
                Property00e78f90 property;
                /* a member the type does not have, or one not read, is passed
                 * over last: its block stands in front of the join (0xc77d00),
                 * behind the arrays' (each arm has its own copy of their end's
                 * move, 0xc772cd, 0xc77332, 0xc77763) */
                if (FUN_00cb7e20(type, record->names0.array.at(place), &property) &&
                    !(property.bits.unknown4 & 2)) {
                    if (referencesOnly) {
                        /* `== 0`: inferred from the order of the two ways at
                         * 0xc75e27 (a value in line, an array behind the jump);
                         * no second place shows it */
                        if (property.bits.isArray == 0)
                            FUN_00c781c0(record, data, &property, each, objectName, 1, 1);
                        data += length;
                    } else if (property.bits.isArray == 0) {
                        data = FUN_00c781c0(record, data, &property, each, objectName, 0, skip);
                    } else if (length) {
                        data = readArray(record, reinterpret_cast<const char *>(member), data,
                                         property, each);
                    }
                } else {
                    data += length;
                }
                member = reinterpret_cast<const FileMember00c74fd0 *>(data);
            }
            ended = true;
        }
        FUN_00c7aac0(&record->objectsC0, Ref00503fb0<Object016b9108>(each));
        /* the end's mark, of an object with no type */
        if (!ended)
            ++end;
        file = reinterpret_cast<const FileObject00c74fd0 *>(end);
        if (i == referred)
            record->object = each;
    }
    if (record->places.count) {
        FUN_00c72290(record, 1);
        FUN_00c72290(record, 0);
    }
    tellRead(record, referred + 1, record->objectsC0.array.size());
    tellRead(record, 0, referred);
    const int unknown1f8 = D_5938c40->unknown1f8;
    if (record->object) {
        if (!unknown1f8 && !(record->object->flags16 & 8) && !record->unknown540) {
            if (TypeListener00cbc5a0 *listener = record->object->type->listener)
                listener->slot1(record->object);
            record->object->flags16 |= 8;
        }
        Object016b9108 *node = record->object;
        if (node && node->isKindOf(D_5939080)) {
            FUN_00c57940(static_cast<Object016b85e0 *>(node), 1);
            if (node->isKindOf(D_5948b00)) {
                const Object016ba468 *root = static_cast<const Object016ba468 *>(node);
                if (!(root->baseName == root->name)) {
                    if (Object016b9108 *geometry = root->held258.get())
                        purgeGeometry(static_cast<Object00b8a230 *>(geometry));
                }
            }
        }
        const u32 read = record->objectsC0.array.size();
        for (u32 i = 0; i < read; ++i)
            record->objectsC0.array.at(i).get()->flags16 &= ~8;
        record->object->flags16 &= ~8;
    }
    if (object && !unknown1f8)
        *object = record->object;
    record->clear();
    return 1;
}

/* FUN_00c781c0: one property of an object read from the bytes of a binary
 * object file (FUN_00c74fd0): names as places in the record's first list,
 * an object as the places of its type's name and its own. A property with
 * the flag 0x40 is copied from the object this one was made from. With
 * `referencesOnly` set only the objects referred to are looked at, with
 * `skip` set a value is passed over; the bytes after the value are handed
 * back */
// NONMATCHING: 5,043 bytes of 5,097, 1,033 of 1,234 instructions aligned (registers masked, round 2348E), `name` as its
// index as in the base (0xc781d4). Left there: what is spilled and where; the register `found` shares, with the
// second question's answer in the base and with the object here (0xc78336); a waiting place's address read behind
// its key's hash (ahead at 0xc7874c), and the key's slot behind the answer's (0xc787df, 0xc787e5): the base's key
// and answer are values of one function
static const char *FUN_00c781c0(Record00c71690 *record, const char *data,
                                const Property00e78f90 *property, Object016b9108 *object, Name name,
                                int referencesOnly, int skip) /* derived name */
{
    if (property->kind == 12) {
        /* a place in the list, read again behind `found`'s test (0xc78a12) */
        const Name *target = record->names0.array.begin() + reinterpret_cast<const int *>(data)[1];
        data += 2 * sizeof(int);
        Object016b9108 *found = 0;
        if (target->index) {
            /* the entry is worked out once (`shl r13, 5` at 0xc78338) */
            const NameTableEntry017ac870 &entry = D_17ac870[target->index];
            if ((property->bits.unknown4 & 0x51) == 0x51)
                found = usableOf(entry);
            /* the null answer first, as a reference made from a name has it
             * (tlg_game_node.h): the flag is tested so at 0xc783a3 and, in
             * FUN_00c1d590, at 0xc1d741 */
            if (!found) {
                found = usableOf(entry);
                if (!(property->bits.unknown4 & 4) && !(property->bits.unknown17 & 1)) {
                    Name key(Name::intern(target->string()));
                    if (resolveName(key))
                        addPlace(record, key, reinterpret_cast<char *>(object) + property->offset,
                                 property->bits.unknown17 & 1);
                }
            } else {
                List00c71690<Name> &names = record->namesE0;
                if (u32(names.next) < names.array.size())
                    names.array.at(names.next) = *target;
                else
                    names.next = names.array.add(*target);
                ++names.next;
                if (*reinterpret_cast<Object016b9108 **>(reinterpret_cast<char *>(object) +
                                                         property->offset) == found)
                    return data;
            }
        }
        if (referencesOnly)
            return data;
        char *value = reinterpret_cast<char *>(object) + property->offset;
        if (!found && target->index &&
            ((property->bits.unknown4 & 4) || (property->bits.unknown17 & 1)) &&
            !(property->bits.unknown4 & 0x40)) {
            Name key(Name::intern(target->string()));
            if (resolveName(key))
                addPlace(record, key, value, property->bits.unknown17 & 1);
        }
        const char *from = 0;
        if (property->bits.unknown4 & 0x40)
            from = originalValue(object, property);
        if (property->bits.unknown17 & 1) {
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
        /* the kind ahead of the parameter, as FUN_009522e0 asks its node's word
         * ahead of its object: the same order of tests comes of it (0xc78209,
         * 0xc78212, 0xc7821b; 0x952369, 0x952372, 0x95237b) */
        if (!records || records->kind != 2 || referencesOnly)
            return data;
        char *value = reinterpret_cast<char *>(object) + property->offset;
        const char *from = 0;
        if (property->bits.unknown4 & 0x40)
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
        if (property->bits.unknown4 & 0x40)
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
                *reinterpret_cast<Value0134a530 *>(value) =
                    *reinterpret_cast<const Value0134a530 *>(from);
                data += sizeof(Value0134a530);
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
                data = readValue<Value0134a530>(data, value, skip);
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
