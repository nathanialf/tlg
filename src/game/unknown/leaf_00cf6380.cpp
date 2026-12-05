/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: no direct caller; the first argument is not read. A
 * resource not yet set up (the byte at +0x94) has its view of the data at
 * +0x28 cleared, then, when it holds data, built from the data's header:
 * three pointers from the offsets at +0x0, +0x8 and +0x10, the three counts
 * at +0x4, +0xc and +0x14, a fourth pointer from +0x18 with its count at
 * +0x1c; the resource is handed to slot 5 of the object at +0xb0 of the
 * object the pointer at 0x5938c40 holds, and marked set up. FUN_00cf65a0
 * undoes it: the mark cleared, slot 6 with the resource, the fourth pointer
 * and its count, then the data's buffer reset (its block released unless
 * it is not its own: tlg_game_buffer00d650e0.h, the flags read again after
 * the release) and the view cleared. */
struct Header00cf6380 { /* derived name */
    u32 offset0;        /* +0x0 */
    int count4;         /* +0x4 */
    u32 offset8;        /* +0x8 */
    int countc;         /* +0xc */
    u32 offset10;       /* +0x10 */
    int count14;        /* +0x14 */
    u32 offset18;       /* +0x18 */
    int count1c;        /* +0x1c */
};

/* derived name: the three pointers and their counts, built from a header */
struct View00cf6380 {
    View00cf6380() : pointer0(0), pointer8(0), pointer10(0), count18(0), count1c(0), count20(0) {}

    explicit View00cf6380(const Header00cf6380 *header)
        : pointer0(reinterpret_cast<const u8 *>(reinterpret_cast<u64>(header) + header->offset0)),
          pointer8(reinterpret_cast<const u8 *>(reinterpret_cast<u64>(header) + header->offset8)),
          pointer10(reinterpret_cast<const u8 *>(reinterpret_cast<u64>(header) + header->offset10)),
          count18(header->count4), count1c(header->countc), count20(header->count14)
    {
    }

    const u8 *pointer0;  /* +0x0 */
    const u8 *pointer8;  /* +0x8 */
    const u8 *pointer10; /* +0x10 */
    int count18;         /* +0x18 */
    int count1c;         /* +0x1c */
    int count20;         /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16b9b20
 * (config/vtables.derived.base.txt, stored by FUN_00cf5c50): a counted
 * object over a block of data. Its complete destructor (0xcf6440) and
 * deleting one (0xcf6670) undo the set-up as FUN_00cf65a0 does, inlined,
 * before the buffer's own destructor (its reset again, the block now null:
 * the stores only) and the base's */
class Object016b9b20 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016b9b20();

    const Header00cf6380 *header() const
    {
        return static_cast<const Header00cf6380 *>(data.block);
    }

    u8 unknown24[0x4];
    Buffer00d650e0 data; /* +0x28: the block is the header */
    u8 unknown40[0x20];
    View00cf6380 view;   /* +0x60 */
    const u8 *pointer88; /* +0x88 */
    int count90;         /* +0x90 */
    bool setUp;          /* +0x94 */
};

class Device05938c40_b0 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(Object016b9b20 *resource, const u8 *data, int count); /* derived name */
    virtual void slot6(Object016b9b20 *resource, const u8 *data, int count); /* derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb0];
    Device05938c40_b0 *unknownb0; /* +0xb0 */
};

extern Object05938c40 *D_5938c40;

void FUN_00cf65a0(Object016b9b20 *resource); /* derived name */

void FUN_00cf6380(void *, Object016b9b20 *resource) /* derived name */
{
    if (resource->setUp)
        return;
    resource->pointer88 = 0;
    resource->count90 = 0;
    resource->view = View00cf6380();
    if (const Header00cf6380 *header = resource->header()) {
        resource->view = View00cf6380(header);
        resource->pointer88 =
            reinterpret_cast<const u8 *>(reinterpret_cast<u64>(header) + header->offset18);
        resource->count90 = header->count1c;
        D_5938c40->unknownb0->slot5(resource, resource->pointer88, resource->count90);
        resource->setUp = true;
    }
}

// NONMATCHING: the complete and deleting destructors (0xcf6440, 0xcf6670; whole module, D1
// 319 bytes against 344, D0 28 against 344): the base keeps both runs of the buffer's stores (the
// undo's reset, then the buffer destructor's, `mov qword [rbx+0x28], 0` twice) and inlines the
// whole of D1 into D0; this build drops the first run and D0 calls D1
Object016b9b20::~Object016b9b20()
{
    FUN_00cf65a0(this);
}

void FUN_00cf65a0(Object016b9b20 *resource) /* derived name */
{
    resource->setUp = false;
    D_5938c40->unknownb0->slot6(resource, resource->pointer88, resource->count90);
    resource->data.reset();
    resource->pointer88 = 0;
    resource->count90 = 0;
    resource->view = View00cf6380();
}

/* derived names: a 64-byte entry of the third table of a resource's view,
 * its id at +0x20; the rest is not traced */
struct Entry00cfe210 { /* derived name */
    u8 unknown0[0x20];
    int id; /* +0x20 */
    u8 unknown24[0x1c];
};

/* derived names: an object over a resource, the id it looks for and the
 * index of the entry found */
struct Object00cfe210 { /* derived name */
    u8 unknown0[0xc8];
    Object016b9b20 *resource; /* +0xc8 */
    int id;                   /* +0xd0 */
    unsigned index;           /* +0xd4: the count when the id is not there */
};

/* derived name: sets the object's resource up (FUN_00cf6380) and finds the
 * entry with the object's id in its view's third table (no direct caller;
 * the first argument is not read) */
void FUN_00cfe210(void *owner, Object00cfe210 *object) /* derived name */
{
    Object016b9b20 *resource = object->resource;
    FUN_00cf6380(owner, resource);
    const unsigned count = resource->view.count20;
    const Entry00cfe210 *entries =
        reinterpret_cast<const Entry00cfe210 *>(resource->view.pointer10);
    object->index = count;
    for (unsigned i = 0; i < count; ++i) {
        if (entries[i].id == object->id) {
            object->index = i;
            return;
        }
    }
}
