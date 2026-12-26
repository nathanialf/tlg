/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_flagtext00d0c910.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_record00c71690.h"
#include "tlg_game_log.h"
#include "tlg_game_source00d0cf80.h"
#include "tlg_game_source00e70120.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_textbuffer00d705f0.h"

/* FUN_00c71690: the lists made empty in order, then the block */
Record00c71690::Record00c71690()
    : everyObject(0), silent(0), object(0), unknown110(0), name118(), size(0), unknown540(0)
{
}

/* FUN_00c718e0: emptied, then the members */
Record00c71690::~Record00c71690()
{
    clear();
}

/* FUN_00c71cf0: the lists released, the places after each name's first
 * deleted, then the table emptied and the size cleared */
void Record00c71690::clear()
{
    object = 0;
    unknown110 = 0;
    names0.array.removeAll();
    names0.array.freeBlock();
    names0.next = 0;
    names20.array.removeAll();
    names20.array.freeBlock();
    names20.next = 0;
    names40.array.removeAll();
    names40.array.freeBlock();
    names40.next = 0;
    objects60.array.release();
    objects60.next = 0;
    objects80.array.release();
    objects80.next = 0;
    objectsA0.array.release();
    objectsA0.next = 0;
    objectsC0.array.release();
    objectsC0.next = 0;
    namesE0.array.removeAll();
    namesE0.array.freeBlock();
    namesE0.next = 0;
    if (places.size()) {
        {
            NameTable<Entry00c7abc0, 128>::Iterator each(places);
            Name name;
            while (Entry00c7abc0 *entry = each.next()) {
                name = entry->name;
                const Name key(name);
                Place00c781c0 *first = entry->value;
                Place00c781c0 *place = first->next;
                while (place) {
                    Place00c781c0 *next = place->next;
                    delete place;
                    place = next;
                }
                first->next = 0;
            }
        }
        places.clear();
    }
    size = 0;
}

/* derived names: the object of an entry found in the record and put in the
 * reference (leaf_00d43f90.cpp) */
int FUN_00d43f90(Member05938c40_38 *record, Ref00503fb0<Object016b9108> *reference,
                 const Name &entry, int mode);

/* derived name: whether a text has a character in it, 1 or 0: the answer of
 * the search itself, as NameTable::contains() has it (0xc723b9 in the loop,
 * 0xc723d0 past its end) */
static inline int containsCharacter(const char *text, char character)
{
    for (; *text; ++text)
        if (*text == character)
            return 1;
    return 0;
}

/* derived name: the places of one name given its object, each as it is
 * marked. The ways out of it, no place (0xc724c2) and the ends of its two
 * walks (0xc725cd, 0xc726ad), all read the reference again (0xc726af) */
static inline void fillPlaces(const Place00c781c0 *place, Object016b9108 *object)
{
    for (; place; place = place->next) {
        if (place->unknown10)
            *static_cast<Object016b9108 **>(place->data) = object;
        else
            static_cast<Ref00503fb0<Object016b9108> *>(place->data)->set(object);
    }
}

/* the object of a name put into the places that wait for it, for the names with
 * a '/' in them alone or for the others alone. The name comes by value: its
 * copy is raised at 0xc72397, ahead of the read of the places (0xc723a0), and
 * dropped last, on the way out for the wrong kind of name as well (0xc72746) */
static inline void fillPlacesOf(Name key, const Place00c781c0 *place, int paths) /* derived name */
{
    if (containsCharacter(key.string(), '/') != paths)
        return;
    Ref00503fb0<Object016b9108> found(objectNamed(key));
    if (!found.get())
        FUN_00d43f90(D_5938c40->unknown38, &found, key, 0);
    fillPlaces(place, found.get());
}

/* FUN_00c72290: the places that wait for the object of a name given it, of
 * the names with a '/' in them alone or of the others alone (0xc723d4). The
 * object is the one the name names, looked up under the registry's lock,
 * else it is asked of the resources; a place marked plain takes the pointer,
 * another a counted reference */
// NONMATCHING: 1,338 bytes of 1,338, 336 instructions of 336, 326 aligned (round 2682C, r82c). Left: at 0xc7238e the
// count's address is made and stored ahead of the raise there, behind it here
void FUN_00c72290(Record00c71690 *record, int paths) /* derived name */
{
    NameTable<Entry00c7abc0, 128>::Iterator each(record->places);
    Name name;
    while (Entry00c7abc0 *entry = each.next()) {
        name = entry->name;
        fillPlacesOf(name, entry->value, paths);
    }
}

extern Type00503fb0 *D_5948af8; /* derived name: InstanceCtx's type (leaf_00e10cd0.cpp) */
extern Type00503fb0 *D_5948b00; /* derived name: SceneRoot's type (leaf_00e10cd0.cpp) */

/* derived name: the properties of a type and of its parents
 * (leaf_00cba3b0.cpp) */
void FUN_00cba3b0(const Type00503fb0 *type, Array002e2940<const Property00e78f90 *> *properties);

/* derived name: raised before each file is written; an object met while one
 * is written keeps the number at +0x14 (0xc74c50, 0xc7283f), by which it is
 * known to have been met already (0xc74e63, 0xc74ef2) */
static u16 D_593a580;

/* derived names: the objects a file holds put in the record's lists, the one
 * handed over first, those it reaches after it (0x3c3 bytes, not written);
 * an object and its members written to a buffer, the first of the file's own
 * marked (0x2006 bytes, not written) */
void FUN_00c74c00(Record00c71690 *record, Object016b9108 *object, int referred);
void FUN_00c727d0(Record00c71690 *record, Object016b9108 *object, TextBuffer00d705f0 *body,
                  int first);

/* derived name: sixteen floats copied one by one (0xc737da to 0xc738a3) */
struct Matrix00c727d0 { /* derived name */

    Matrix00c727d0(const Matrix00c727d0 &o)
    {
        for (int i = 0; i < 16; ++i)
            m[i] = o.m[i];
    }

    float m[16];
};

/* derived name: two floats copied one by one (0xc73693 to 0xc736a2) */
struct Vector2_00c727d0 { /* derived name */

    Vector2_00c727d0(const Vector2_00c727d0 &o) : x(o.x), y(o.y) {}

    float x;
    float y;
};

/* derived name: three floats copied one by one (0xc736f5 to 0xc7372f) */
struct Vector00c727d0 { /* derived name */

    Vector00c727d0(const Vector00c727d0 &o) : x(o.x), y(o.y), z(o.z) {}

    float x;
    float y;
    float z;
};

/* derived name: whether an object can be named in a file: not released, of a
 * type whose objects may be */
static inline bool isWritable(const Object016b9108 *object)
{
    return !(object->flags16 & 1) && object->type && !(object->type->flags & 1);
}

/* derived name: the name of an object's type, "" for none */
static inline const char *typeName(const Object016b9108 *object)
{
    return object && isWritable(object) ? object->type->name.string() : "";
}

/* derived name: an array's elements: the bytes that follow, the number, each
 * element by itself (nine kinds, 0xc72a9f to 0xc730d5) */
template <class T>
static inline void writeElements(Record00c71690 *record, TextBuffer00d705f0 *body,
                                 const void *value)
{
    const Array05943280<T> &array = *static_cast<const Array05943280<T> *>(value);
    const u32 size = array.size();
    const u32 count = size;
    const u32 bytes = size * sizeof(T) + sizeof(u32);
    body->FUN_00d70520(&bytes, sizeof(bytes));
    body->FUN_00d70520(&count, sizeof(count));
    record->size += sizeof(u32);
    for (u32 i = 0; i < size; ++i) {
        body->FUN_00d70520(&array.at(i), sizeof(T));
        record->size += sizeof(T);
    }
}

/* derived name: a single value: its size and a copy of it */
template <class T>
static inline void writeValue(Record00c71690 *record, TextBuffer00d705f0 *body, const void *from)
{
    const T value(*static_cast<const T *>(from));
    const u32 bytes = sizeof(T);
    body->FUN_00d70520(&bytes, sizeof(bytes));
    body->FUN_00d70520(&value, sizeof(value));
    record->size += sizeof(T);
}

/* derived name: a name's place in the file */
static inline void writePlace(Record00c71690 *record, TextBuffer00d705f0 *body, int place)
{
    const u32 bytes = sizeof(place);
    body->FUN_00d70520(&bytes, sizeof(bytes));
    body->FUN_00d70520(&place, sizeof(place));
    record->size += sizeof(place);
}

/* derived name: an object as the places of its type's name and of its own,
 * both empty for none */
static inline void writeObject(Record00c71690 *record, TextBuffer00d705f0 *body,
                               const Object016b9108 *object)
{
    const Name type(Name::intern(typeName(object)));
    const Name name(object && isWritable(object) ? object->name.retained() : 0);
    const int typePlace = FUN_013aa640(&record->names0, type);
    const int namePlace = FUN_013aa640(&record->names0, name);
    const u32 bytes = sizeof(typePlace) + sizeof(namePlace);
    body->FUN_00d70520(&bytes, sizeof(bytes));
    body->FUN_00d70520(&typePlace, sizeof(typePlace));
    body->FUN_00d70520(&namePlace, sizeof(namePlace));
    record->size += sizeof(typePlace) + sizeof(namePlace);
}

/* derived name: a text made empty */
static inline void clearText(String01331840 &text)
{
    text.length = 0;
    text.text[0] = 0;
    text.text[sizeof(text.text) - 1] = 0;
}

/* derived name: a property's bytes (kind 11) written to a file of their own,
 * named by the object and the property, behind their header with its size
 * made theirs (0xc73a99 to 0xc73ac2); the file is removed when there are
 * none, and nothing is done for a buffer with the flag 0x10 (0xc73a1a) */
static inline void writeData(const char *object, const char *property, const FileData00d44b30 *data)
{
    FileSystem05938c40 *files = D_5938c40->fileSystem;
    String01331840 path;
    clearText(path);
    if (data->flags & 0x10)
        return;
    FUN_00317070(&path, "%s/%s.%s", D_5938c40->unknowne8.get()->dataDirectory.string(), object,
                 property);
    const u32 size = data->count;
    if (size) {
        files->makeDirectories(path.text, 3);
        void *file = files->open(path.text, 1);
        if (file) {
            DataHeader00d44b30 head(data->header);
            head.size = size;
            files->write(file, &head, sizeof(head));
            files->write(file, data->block, size);
            files->close(file);
            D_5938c40->unknown38->source->written(17, path.text);
        }
    } else {
        files->remove(path.text);
    }
}

/* FUN_00c727d0: the object's names, then each of its type's properties that
 * is kept: the place of its name, the size of its value and the value; names
 * and objects as places in the record's first list of names */
// NONMATCHING: 6,779 bytes of 8,198: the address of the object's type is formed once and read
// through in the base (0xc72846), the properties' block read again each turn (0xc729c0), the values
// of kinds 7 and 8 copied by dwords (0xc737da), kind 12 written in two places (0xc73d29, 0xc7411e)
void FUN_00c727d0(Record00c71690 *record, Object016b9108 *object, TextBuffer00d705f0 *body,
                  int first)
{
    if (!record->everyObject && !isWritable(object))
        return;
    object->unknown14 = D_593a580;
    if (!record->silent) {
        if (TypeListener00cbc5a0 *listener = object->type->listener)
            listener->writing(object);
    }
    const int typePlace = FUN_013aa640(&record->names0, object->type->name);
    const int namePlace = FUN_013aa640(&record->names0, object->name);
    const int name10Place = FUN_013aa640(&record->names0, object->name10);
    body->FUN_00d70520(&typePlace, sizeof(typePlace));
    body->FUN_00d70520(&namePlace, sizeof(namePlace));
    body->FUN_00d70520(&name10Place, sizeof(name10Place));
    record->size += sizeof(typePlace) + sizeof(namePlace) + sizeof(name10Place);
    {
        Array002e2940<const Property00e78f90 *> properties;
        FUN_00cba3b0(object->type, &properties);
        for (u32 i = 0; i < properties.size(); ++i) {
            const Property00e78f90 *property = properties.at(i);
            if (property->bits.unknown4 & 2)
                continue;
            const int place = FUN_013aa640(&record->names0, property->name14);
            body->FUN_00d70520(&place, sizeof(place));
            record->size += sizeof(place) + sizeof(u32);
            const char *value = reinterpret_cast<const char *>(object) + property->offset;
            if (property->bits.isArray) {
                switch (property->kind) {
                case 0:
                    writeElements<int>(record, body, value);
                    break;
                case 1:
                    writeElements<u32>(record, body, value);
                    break;
                case 2:
                    writeElements<s64>(record, body, value);
                    break;
                case 3:
                    writeElements<u64>(record, body, value);
                    break;
                case 4:
                    writeElements<float>(record, body, value);
                    break;
                case 5:
                    writeElements<Vector2_00c727d0>(record, body, value);
                    break;
                case 6:
                    writeElements<Vector00c727d0>(record, body, value);
                    break;
                case 7:
                    writeElements<Float4>(record, body, value);
                    break;
                case 8:
                    writeElements<Matrix00c727d0>(record, body, value);
                    break;
                case 9:
                    writeElements<Value0134a530>(record, body, value);
                    break;
                case 10: {
                    const Array05943280<Name> &names =
                        *reinterpret_cast<const Array05943280<Name> *>(value);
                    const u32 size = names.size();
                    const u32 count = size;
                    const u32 bytes = size * sizeof(int) + sizeof(u32);
                    body->FUN_00d70520(&bytes, sizeof(bytes));
                    body->FUN_00d70520(&count, sizeof(count));
                    record->size += sizeof(u32);
                    for (u32 k = 0; k < size; ++k) {
                        const int each = FUN_013aa640(&record->names0, names.at(k));
                        body->FUN_00d70520(&each, sizeof(each));
                        record->size += sizeof(each);
                        if (object->isKindOf(D_5948b00)) {
                            if (!strcmp(property->name14.string(), "baseName") && names.at(k).index)
                                FUN_013aa640(&record->names20, names.at(k));
                        } else if (object->isKindOf(D_5948af8)) {
                            if (!strcmp(property->name14.string(), "baseName") && names.at(k).index)
                                FUN_013aa640(&record->names40, names.at(k));
                        }
                    }
                    break;
                }
                case 12: {
                    const Array05943280<Object016b9108 *> &objects =
                        *reinterpret_cast<const Array05943280<Object016b9108 *> *>(value);
                    u32 count = 0;
                    for (u32 k = 0; k < objects.size(); ++k)
                        if (objects.at(k) && isWritable(objects.at(k)))
                            ++count;
                    if (count) {
                        const u32 bytes = count * (2 * sizeof(int)) + sizeof(u32);
                        body->FUN_00d70520(&bytes, sizeof(bytes));
                        body->FUN_00d70520(&count, sizeof(count));
                        record->size += sizeof(u32);
                        for (u32 k = 0; k < objects.size(); ++k) {
                            const Object016b9108 *held = objects.at(k);
                            const Name type(Name::intern(typeName(held)));
                            const Name name(held && isWritable(held) ? held->name.retained() : 0);
                            if (name.index) {
                                int each = FUN_013aa640(&record->names0, type);
                                body->FUN_00d70520(&each, sizeof(each));
                                record->size += sizeof(each);
                                each = FUN_013aa640(&record->names0, name);
                                body->FUN_00d70520(&each, sizeof(each));
                                record->size += sizeof(each);
                            }
                        }
                    } else {
                        const u32 bytes = sizeof(u32);
                        count = 0;
                        body->FUN_00d70520(&bytes, sizeof(bytes));
                        body->FUN_00d70520(&count, sizeof(count));
                        record->size += sizeof(u32);
                    }
                    break;
                }
                case 14: {
                    const Source00d0cf80 *records =
                        static_cast<const Source00d0cf80 *>(property->enumeration);
                    const int size = records->records(value);
                    const int count = size;
                    const int each = records->size;
                    const u32 bytes = each * size + sizeof(u32);
                    body->FUN_00d70520(&bytes, sizeof(bytes));
                    body->FUN_00d70520(&count, sizeof(count));
                    record->size += sizeof(u32);
                    for (int k = 0; k != size; ++k) {
                        body->FUN_00d70520(records->record(value, k), each);
                        record->size += each;
                    }
                    break;
                }
                default:
                    FUN_00c831d0(0, "error %s", property->name14.string());
                    break;
                }
            } else {
                switch (property->kind) {
                case 0: {
                    const int number = *reinterpret_cast<const int *>(value);
                    if (property->enumeration) {
                        if (property->enumeration->kind == 0) {
                            const Name name(Name::intern(
                                static_cast<const ValueNames00c8c570 *>(property->enumeration)
                                    ->name(number, "<ERROR>")));
                            char text[0x1000];
                            snprintf(text, sizeof(text) - 1, "%s", name.string());
                            writePlace(record, body,
                                       FUN_013aa640(&record->names0, Name(Name::intern(text))));
                        }
                    } else {
                        const u32 bytes = sizeof(number);
                        body->FUN_00d70520(&bytes, sizeof(bytes));
                        body->FUN_00d70520(&number, sizeof(number));
                        record->size += sizeof(number);
                    }
                    break;
                }
                case 1: {
                    const u32 number = *reinterpret_cast<const u32 *>(value);
                    if (const Object016c7020 *names =
                            static_cast<const Object016c7020 *>(property->enumeration)) {
                        String01331840 text;
                        clearText(text);
                        FUN_00d0c910(names, number & names->mask, &text);
                        writePlace(record, body,
                                   FUN_013aa640(&record->names0, Name(Name::intern(text.text))));
                    } else {
                        const u32 bytes = sizeof(number);
                        body->FUN_00d70520(&bytes, sizeof(bytes));
                        body->FUN_00d70520(&number, sizeof(number));
                        record->size += sizeof(number);
                    }
                    break;
                }
                case 2:
                    writeValue<s64>(record, body, value);
                    break;
                case 3:
                    writeValue<u64>(record, body, value);
                    break;
                case 4:
                    writeValue<float>(record, body, value);
                    break;
                case 5:
                    writeValue<Vector2_00c727d0>(record, body, value);
                    break;
                case 6:
                    writeValue<Vector00c727d0>(record, body, value);
                    break;
                case 7:
                    writeValue<Float4>(record, body, value);
                    break;
                case 8:
                    writeValue<Matrix00c727d0>(record, body, value);
                    break;
                case 9:
                    writeValue<Value0134a530>(record, body, value);
                    break;
                case 10: {
                    const Name name(*reinterpret_cast<const Name *>(value));
                    char text[0x1000];
                    snprintf(text, sizeof(text) - 1, "%s", name.string());
                    writePlace(record, body,
                               FUN_013aa640(&record->names0, Name(Name::intern(text))));
                    if (object->isKindOf(D_5948b00)) {
                        if (!strcmp(property->name14.string(), "baseName") && name.index &&
                            !(name == object->name))
                            FUN_013aa640(&record->names20, name);
                    } else if (object->isKindOf(D_5948af8)) {
                        if (!strcmp(property->name14.string(), "baseName") && name.index &&
                            !(name == object->name))
                            FUN_013aa640(&record->names40, name);
                    }
                    break;
                }
                case 11: {
                    const u32 bytes = 0;
                    body->FUN_00d70520(&bytes, sizeof(bytes));
                    writeData(object->name.string(), property->name14.string(),
                              reinterpret_cast<const FileData00d44b30 *>(value));
                    break;
                }
                case 12:
                    if (first && property->name14 == D_5949950[3]) {
                        const Name none;
                        const int each = FUN_013aa640(&record->names0, none);
                        const u32 bytes = 2 * sizeof(each);
                        body->FUN_00d70520(&bytes, sizeof(bytes));
                        body->FUN_00d70520(&each, sizeof(each));
                        body->FUN_00d70520(&each, sizeof(each));
                        record->size += 2 * sizeof(each);
                    } else if (property->bits.unknown17 & 1) {
                        Object016b9108 *const *held =
                            reinterpret_cast<Object016b9108 *const *>(value);
                        writeObject(record, body, held ? *held : 0);
                    } else {
                        writeObject(record, body,
                                    *reinterpret_cast<Object016b9108 *const *>(value));
                    }
                    break;
                case 13: {
                    const Name name(*reinterpret_cast<const Name *>(value));
                    char text[0x1000];
                    snprintf(text, sizeof(text) - 1, "%s", name.string());
                    writePlace(record, body,
                               FUN_013aa640(&record->names0, Name(Name::intern(text))));
                    break;
                }
                case 14: {
                    const u32 bytes = property->enumeration->size;
                    const u32 size = bytes;
                    body->FUN_00d70520(&bytes, sizeof(bytes));
                    body->FUN_00d70520(value, size);
                    record->size += size;
                    break;
                }
                default:
                    FUN_00c831d0(0, "error %s", property->name14.string());
                    break;
                }
            }
        }
    }
    const int end = -1;
    body->FUN_00d70520(&end, sizeof(end));
    record->size += sizeof(end);
}

/* derived name: the length a name is written with: one for the empty name,
 * whose string is then its end (0xc749c1) */
static inline u32 writtenLength(const Name &name)
{
    const u32 length = name.length();
    return length ? length : 1;
}

/* derived name: the gathered objects written: the head begun, the objects,
 * those referred to first (last to first), then the three lists of names,
 * each a count and the names as a length and the bytes, then the head (its
 * locals are done with before the buffers are tested: the stack guard's
 * address is loaded again in the last call's block, 0xc74bbd) */
static inline void writeObjects(Record00c71690 *record, TextBuffer00d705f0 *head,
                                TextBuffer00d705f0 *body)
{
    Source00e70120 *source = D_5938c40->unknown38->source;
    const FileKind00e70120 *kind = source ? source->kind("json") : 0;
    ObjectFileHead00c747e0 file = {};
    /* the words as the file holds them, beside the numbers the loops go on
     * with (0xc74963 and 0xc74967, 0xc749cb and 0xc749de) */
    int count;
    int length;
    file.unknown0 = 1;
    file.version = kind ? kind->version : -1;
    file.objects = sizeof(file);
    file.count = record->objects80.array.size() + record->objectsA0.array.size();
    file.unfinished = 1;
    record->size += sizeof(file);
    const u32 referred = record->objectsA0.array.size();
    for (int i = referred - 1; i >= 0; --i)
        FUN_00c727d0(record, record->objectsA0.array.at(i).get(), body, 0);
    const u32 objects = record->objects80.array.size();
    for (u32 i = 0; i < objects; ++i)
        FUN_00c727d0(record, record->objects80.array.at(i).get(), body, i == 0);
    const u32 names0 = record->size;
    file.name = FUN_013aa640(&record->names0, record->objects80.array.at(0).get()->name);
    file.referred = referred;
    const u32 count0 = record->names0.array.size();
    count = count0;
    body->FUN_00d70520(&count, sizeof(count));
    record->size += sizeof(u32);
    for (u32 i = 0; i < count0; ++i) {
        const u32 bytes = writtenLength(record->names0.array.at(i));
        length = bytes;
        body->FUN_00d70520(&length, sizeof(length));
        body->FUN_00d70520(record->names0.array.at(i).string(), bytes);
        record->size += sizeof(u32) + bytes;
    }
    const u32 names20 = record->size;
    const u32 count20 = record->names20.array.size();
    count = count20;
    body->FUN_00d70520(&count, sizeof(count));
    for (u32 i = 0; i < count20; ++i) {
        const u32 bytes = writtenLength(record->names20.array.at(i));
        length = bytes;
        body->FUN_00d70520(&length, sizeof(length));
        body->FUN_00d70520(record->names20.array.at(i).string(), bytes);
    }
    const u32 names40 = record->size;
    const u32 count40 = record->names40.array.size();
    count = count40;
    body->FUN_00d70520(&count, sizeof(count));
    for (u32 i = 0; i < count40; ++i) {
        const u32 bytes = writtenLength(record->names40.array.at(i));
        length = bytes;
        body->FUN_00d70520(&length, sizeof(length));
        body->FUN_00d70520(record->names40.array.at(i).string(), bytes);
    }
    length = -1;
    body->FUN_00d70520(&length, sizeof(length));
    length = 0;
    body->FUN_00d70520(&length, sizeof(length));
    file.names0 = names0;
    file.names20 = names20;
    file.names40 = names40;
    file.unfinished = 0;
    head->FUN_00d70520(&file, sizeof(file));
}

/* FUN_00c747e0: the objects gathered and, when there are any, written */
int FUN_00c747e0(Record00c71690 *record, Object016b9108 *object, TextBuffer00d705f0 *head,
                 TextBuffer00d705f0 *body)
{
    ++D_593a580;
    record->clear();
    FUN_00c74c00(record, object, 0);
    if (!record->objects80.array.size())
        return 0;
    writeObjects(record, head, body);
    if (head->size() && body->size())
        return 1;
    return 0;
}
