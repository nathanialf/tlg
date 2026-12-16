/* src/include/tlg_game_object016a79b0.h: the class whose vtable is at
 * 0x16a79b0 and the entries of its tables (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A79B0_H
#define TLG_GAME_OBJECT016A79B0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object an entry owns, deleted through its virtual
 * destructor (slot 1, `call [rax+8]`). Its class is not traced. */
class Object013480b0 /* derived name */
{
  public:
    virtual ~Object013480b0();

    u8 unknown8[0x8];
    /* +0x10: names (FUN_00312520 adds each to the condor's +0x530) */
    Array05943280<Name> names10;
};

/* derived names: an entry of the tables of 12 buckets at +0x28c8 and
 * +0x2948 of Object016a79b0 (two calls of FUN_013480b0): the hash, the
 * name, the object it owns, the next. The entry deletes its object, then its name is
 * released. */
struct Entry013480b0 /* derived name */
{
    ~Entry013480b0()
    {
        delete object;
    }

    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    Object013480b0 *object; /* +0x8 */
    Entry013480b0 *next;    /* +0x10 */
};

/* derived names: an entry of the inner tables of 24 buckets, 0x18 bytes:
 * the hash, the name, a float value (FUN_004070b0 hands it on and copies
 * it), 4 bytes not traced, the next */
struct InnerEntry013481a0 /* derived name */
{
    u32 hash;    /* +0x0 */
    Name name;   /* +0x4 */
    float value; /* +0x8 */
    u8 paddingc[0x4];
    InnerEntry013481a0 *next; /* +0x10 */
};

/* derived names: an entry of the five tables of 256 buckets from +0x28 of
 * Object016a79b0: the hash, the name, a table of its own it deletes (its
 * destructor inlined, then operator delete), the next. The table is deleted
 * before the name is released. */
struct Entry013481a0 /* derived name */
{
    ~Entry013481a0()
    {
        delete value;
    }

    u32 hash;                                 /* +0x0 */
    Name name;                                /* +0x4 */
    NameTable<InnerEntry013481a0, 24> *value; /* +0x8: the name's value, a table */
    Entry013481a0 *next;                      /* +0x10 */
};

/* derived names: a range of values of a link (48 bytes): from `low` up to
 * `high` (a negative high has no bound: 99999), and with flag 2 a name of
 * its own at +0x10 */
struct Range002e1b30 { /* derived name */
    int low;           /* +0x0 */
    int high;          /* +0x4 */
    unsigned flags;    /* +0x8: bit 1, the range has its own name */
    u8 unknownc[0x4];
    Name name; /* +0x10 */
    u8 unknown14[0x1c];
};

/* derived names: a link of a chain, the class whose vtable is at 0x16c72b8
 * (config/vtables.derived.base.txt: stored where the script's
 * "Ai2RegisterCondorTransition", FUN_00295700, makes one, 0x58 bytes): its
 * length at +0x10, its kind at +0x14 (-1, 0 or 1 end the chain), its nine
 * names at +0x18 and its ranges at +0x40, the first two of which are not
 * searched. Its entry in the table at +0x29c8 of Object016a79b0 deletes it
 * through its virtual destructor (slot 1, `call [rax+8]`, in that class's
 * destructor). A counted class of three
 * slots (the vtable ends at 0x16c72e0). */
class Object016c72b8 : public Counted00c14bc0 /* derived name */
{
  public:
    /* empty: the two floats, the kind and the nine names cleared after
     * the counted class's count (`mov dword [rbx+8], 0` before the vptr's
     * store, 0x295b0b), the ranges an empty array */
    Object016c72b8() : unknownc(0.0f), length(0.0f), kind(0) {}

    virtual ~Object016c72b8();

    /* the name a value starts from: the first range searched that holds
     * it gives its own name when it has one; else the link's. Returned by
     * value: each return copies its name into the caller's (the two
     * reference raises apart, the index read after them from either) */
    Name nameOf(int value) const /* derived name */
    {
        for (unsigned i = 2; i < ranges.size(); ++i) {
            const Range002e1b30 &range = ranges.at(i);
            int high = range.high < 0 ? 99999 : range.high;
            if (range.low <= value && value < high) {
                if (range.flags & 2)
                    return range.name;
                break;
            }
        }
        return names[1];
    }

    /* +0xc: what a link after the first adds to the chain's length
     * (FUN_003bd570 sums the first link's length and the others' +0xc) */
    float unknownc;
    float length; /* +0x10 */
    int kind;     /* +0x14 */
    /* +0x18: its nine names (the script's list, FUN_00295700); the first
     * two are the names at its two ends, read at a side's index
     * (FUN_002e24a0: `mov eax, [r15+r12*4+0x18]`); the second, at +0x1c,
     * the link after it */
    Name names[9];
    Array01343a80<Range002e1b30> ranges; /* +0x40: its lock at +0x54 */
};

/* derived names: an entry of the links' table by name (24 bytes), the
 * link deleted with it before its name is released */
struct LinkEntry002e1b30 { /* derived name */

    ~LinkEntry002e1b30()
    {
        delete value;
    }

    unsigned hash;           /* +0x0 */
    Name name;               /* +0x4 */
    Object016c72b8 *value;   /* +0x8 */
    LinkEntry002e1b30 *next; /* +0x10 */
};

/* derived names: an entry of the table of 256 buckets at +0x2a40 of
 * Object016a79b0: the hash, the name, a list of names of its own it deletes
 * (the names released, the block given back, then operator delete), the
 * next. The list is deleted before the name is released. */
struct Entry01347f20 /* derived name */
{
    ~Entry01347f20()
    {
        delete value;
    }

    u32 hash;                   /* +0x0 */
    Name name;                  /* +0x4 */
    Array01343a80<Name> *value; /* +0x8 */
    Entry01347f20 *next;        /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16a79b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00293900 and its
 * destructor FUN_00293bf0), derived from Object016b9108. Its tables are
 * traced where the destructor tears them down, the last first: the table of
 * lists at +0x2a40 (FUN_01347f20 empties it), the table of 10 buckets at
 * +0x29c8 (in line), the two of 12 buckets (FUN_013480b0) and the five of
 * tables (FUN_013481a0 empties each). The destructor is the class's key
 * function (leaf_00293bf0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016a79b0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00293900 (0x293a0d to 0x293bb0): the
     * tables emptied in order (each 256-bucket one a memset of its buckets
     * and lists, then its pool), then 1 at +0x2a38, stored last */
    Object016a79b0(const Name &name) : Object016b9108(name)
    {
        unknown2a38 = 1;
    }

    virtual ~Object016a79b0();

    /* the list of names of a name, a new empty one made for a name not
     * there: the entry's place filled after the insert (FUN_00295d50,
     * FUN_00aaba60: the call of FUN_01349280, then the allocation) */
    Array01343a80<Name> *listOf(const Name &name) /* derived name */
    {
        if (Entry01347f20 *entry = lists2a40.find(name.index))
            return entry->value;
        Array01343a80<Name> **place = lists2a40.insert(name, name.index);
        *place = new Array01343a80<Name>;
        return *place;
    }

    /* the entry of a name in the table at +0x2948, null for none (the
     * condor's slot 23, FUN_00312520: the walk of its bucket in line, the
     * entry's object used untested) */
    Entry013480b0 *objectEntry(const Name &name) const /* derived name */
    {
        return objects2948.find(name.index);
    }

    /* the table of a kind, null for another (FUN_004070b0: a jump table on
     * kind - 1, 4 and 5 sharing one) */
    NameTable<Entry013481a0, 256> *tablesOf(int kind) /* derived name */
    {
        NameTable<Entry013481a0, 256> *tables = 0;
        switch (kind) {
        case 4:
        case 5:
            tables = &tables848;
            break;
        case 1:
            tables = &tables1068;
            break;
        case 2:
            tables = &tables28;
            break;
        case 3:
            tables = &tables1888;
            break;
        case 6:
            tables = &tables20a8;
            break;
        }
        return tables;
    }

  private:
    u8 unknown24[0x4];
    NameTable<Entry013481a0, 256> tables28;   /* +0x28 */
    NameTable<Entry013481a0, 256> tables848;  /* +0x848 */
    NameTable<Entry013481a0, 256> tables1068; /* +0x1068 */
    NameTable<Entry013481a0, 256> tables1888; /* +0x1888 */
    NameTable<Entry013481a0, 256> tables20a8; /* +0x20a8 */
    NameTable<Entry013480b0, 12> objects28c8; /* +0x28c8 */
    NameTable<Entry013480b0, 12> objects2948; /* +0x2948 */

  public:
    NameTable<LinkEntry002e1b30, 10> links; /* +0x29c8: the links by name (FUN_002e14e0) */

    /* +0x2a38: nonzero for the script's "Ai2RegisterCondorTransition" to
     * register a link (FUN_00295700: `cmp dword [r15+0x2a38], 0`) */
    int unknown2a38;

    /* +0x2a40: lists of names by name (the script's
     * "Ai2RegisterPlayerGazeLocators", FUN_00295d50, fills them) */
    NameTable<Entry01347f20, 256> lists2a40;
};

/* the insert of the lists' table is compiled once, in its own unit
 * (leaf_01349280.cpp), and called by both its users (FUN_00295d50,
 * FUN_00aaba60) */
extern template Array01343a80<Name> **NameTable<Entry01347f20, 256>::insert(const Name &, unsigned);

#endif
