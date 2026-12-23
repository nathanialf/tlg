/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_record00c71690.h"
#include "tlg_game_textbuffer00d705f0.h"

/* FUN_00c71690: the lists made empty in order, then the block */
Record00c71690::Record00c71690()
    : unknown100(0), unknown108(0), unknown110(0), name118(), size(0), unknown540(0)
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
    unknown108 = 0;
    unknown110 = 0;
    names0.array.removeAll();
    names0.array.freeBlock();
    names0.unknown18 = 0;
    names20.array.removeAll();
    names20.array.freeBlock();
    names20.unknown18 = 0;
    names40.array.removeAll();
    names40.array.freeBlock();
    names40.unknown18 = 0;
    objects60.array.release();
    objects60.unknown18 = 0;
    objects80.array.release();
    objects80.unknown18 = 0;
    objectsA0.array.release();
    objectsA0.unknown18 = 0;
    objectsC0.array.release();
    objectsC0.unknown18 = 0;
    namesE0.array.removeAll();
    namesE0.array.freeBlock();
    namesE0.unknown18 = 0;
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
