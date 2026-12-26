/* src/include/tlg_game_record00c71690.h: a record built on its callers'
 * stacks, FUN_00c71690 its constructor and FUN_00c718e0 its destructor
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD00C71690_H
#define TLG_GAME_RECORD00C71690_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: one of the record's lists, filled again from its start: a
 * locked array and the place the next element takes, cleared with it */
template <class T>
struct List00c71690 /* derived name */
{
    List00c71690() : next(0) {}

    Array01343a80<T> array; /* +0x0 */
    int next;               /* +0x18: past the elements used so far (FUN_013aa640, FUN_00c7aac0) */

    /* derived name: the index of the element equal to `value`, which is
     * appended when there is none (0x13aa686 to 0x13aa7e9: the found index
     * is returned untested, the appended one is the count read before the
     * search) */
    int indexOrAppend(const T &value); /* derived name */
};

template <class T> int List00c71690<T>::indexOrAppend(const T &value)
{
    const u32 size = array.size();
    for (u32 i = 0; i < size; ++i)
        if (array[i] == value)
            return i;
    new (array.append()) T(value);
    return size;
}

/* derived name: the place of a name in a list of names, which takes it when
 * it does not hold it (leaf_013aa640.cpp) */
int FUN_013aa640(List00c71690<Name> *names, const Name &name);

/* derived name: the next place of a list of references takes one
 * (leaf_00c7aac0.cpp): the record's objectsA0 and objects80 in FUN_00c74c00
 * (`lea rdi, [rax+0xa0]` at 0xc74c76, `sub rdi, -0x80` at 0xc74cff) */
void FUN_00c7aac0(List00c71690<Ref00503fb0<Object016b9108>> *list,
                  const Ref00503fb0<Object016b9108> &reference);

/* derived names: a place that refers to a name, 0x18 bytes of the general
 * heap, the places of one name linked (FUN_00c781c0 makes one and puts it
 * before the name's others at 0xc78930) */
struct Place00c781c0 /* derived name */
{
    void *data;          /* +0x0 */
    Place00c781c0 *next; /* +0x8 */
    bool unknown10;      /* +0x10 */
};

/* derived names: an entry of the record's table, 0x18 bytes: the hash (the
 * name's index) at +0x0, the name at +0x4, its places, the next entry */
struct Entry00c7abc0 /* derived name */
{
    Entry00c7abc0() {}

    ~Entry00c7abc0()
    {
        delete value;
    }

    u32 hash;             /* +0x0 */
    Name name;            /* +0x4 */
    Place00c781c0 *value; /* +0x8 */
    Entry00c7abc0 *next;  /* +0x10 */
};

/* derived names: a 0x548-byte record built on its callers' stacks
 * (FUN_001db8b0 at 0x1dbcdc and 0x1dbe53, FUN_00a26280, FUN_00a267c0,
 * FUN_00a26970, FUN_00d44e50, FUN_00d45610): the names, the objects and the
 * places of the names a binary object file is written from (FUN_00c747e0
 * writes the lists' counts and strings) */
class Record00c71690 /* derived name */
{
  public:
    Record00c71690();
    ~Record00c71690(); /* FUN_00c718e0 */

    void clear(); /* derived name: FUN_00c71cf0 */

    List00c71690<Name> names0;                           /* +0x0 */
    List00c71690<Name> names20;                          /* +0x20 */
    List00c71690<Name> names40;                          /* +0x40 */
    List00c71690<Ref00503fb0<Object016b9108>> objects60; /* +0x60 */
    List00c71690<Ref00503fb0<Object016b9108>> objects80; /* +0x80 */
    List00c71690<Ref00503fb0<Object016b9108>> objectsA0; /* +0xa0 */
    List00c71690<Ref00503fb0<Object016b9108>> objectsC0; /* +0xc0 */
    List00c71690<Name> namesE0;                          /* +0xe0 */
    /* derived names: +0x100: not 0 to write an object no thread may use as
     * well (0xc72813); +0x104: not 0 to write without the listener of the
     * object's type being told (0xc72855) */
    int everyObject;
    int silent;
    /* +0x108: the object the file was written from, once it is read (0xc77e84) */
    Object016b9108 *object;               /* derived name */
    u64 unknown110;                       /* +0x110 */
    Name name118;                         /* +0x118 */
    u32 size;                             /* +0x11c */
    NameTable<Entry00c7abc0, 128> places; /* +0x120 */
    int unknown540;                       /* +0x540 */
};

class TextBuffer00d705f0; /* tlg_game_textbuffer00d705f0.h */

/* the object a name names into `object` when this thread may use it and its
 * type is `type` itself, else null (leaf_00c6c310_named.cpp) */
void findObjectOf(const Name &name, const Type00503fb0 *type, void *&object); /* derived name */

/* the object a name names, held by a reference, looked up under the
 * registry's lock (leaf_00c6c310_named.cpp) */
Ref00503fb0<Object016b9108> objectNamed(const Name &name); /* derived name */

/* derived names: the head of a binary object file, 0x2c bytes, as
 * FUN_00c747e0 writes it and FUN_00c74fd0 reads it (0xc7501a to 0xc75084):
 * where the objects and the three lists of names start, the number of the
 * objects and of those among them that are only referred to, which come
 * first, and the place of the first object's name */
struct ObjectFileHead00c747e0 { /* derived name */
    int unknown0;               /* +0x0: 1 */
    int version;                /* +0x4: the kind's (FileKind00e70120), -1 without one */
    u32 objects;                /* +0x8 */
    u32 names0;                 /* +0xc */
    u32 names20;                /* +0x10 */
    u32 names40;                /* +0x14 */
    u32 count;                  /* +0x18 */
    u32 referred;               /* +0x1c */
    int name;                   /* +0x20 */
    int unfinished;             /* +0x24: 1 until the names are written; refused (0xc7503c) */
    int unknown28;              /* +0x28: 0 */
};

static_assert(sizeof(ObjectFileHead00c747e0) == 0x2c, "ObjectFileHead00c747e0");

/* derived name: an object written as a binary object file: its head to one
 * buffer, its names and members to the other; nonzero when both hold
 * something (FUN_00a26280 and FUN_00d44e50 put the second behind the
 * first) */
int FUN_00c747e0(Record00c71690 *record, Object016b9108 *object, TextBuffer00d705f0 *head,
                 TextBuffer00d705f0 *body);

/* derived name: an object read back from the bytes of a binary object file
 * into `object`, nonzero when it was (leaf_00c781c0.cpp) */
int FUN_00c74fd0(Record00c71690 *record, const void *data, u32 size, Object016b9108 **object);

#endif
