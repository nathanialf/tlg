/* src/include/tlg_game_object01388080.h: the commands of the queue at +0xb0
 * of the object the pointer at 0x5938c40 holds, and the queue (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01388080_H
#define TLG_GAME_OBJECT01388080_H

#include <new>
#include <stddef.h>

#include "tlg_game_boxquery013398d0.h"
#include "tlg_game_record008e3510.h"
#include "tlg_math.h"
#include "tlg_game_filerecord00e5b7e0.h"
#include "tlg_game_loader013b7c50.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object01345900.h"
#include "tlg_game_object01367090.h"
#include "tlg_game_readlock.h"
#include "tlg_game_reftable016bae90.h"
#include "tlg_game_mutex.h"
#include "tlg_game_task00ce9460.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016b9a08.h"
#include "tlg_game_object016b9b20.h"
#include "tlg_game_emitters05938c40.h"
#include "tlg_game_object013b9d70.h"
#include "tlg_game_object016b89c8.h"
#include "tlg_game_object00cef280.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_soundlistenerext.h"
#include "tlg_game_table00205f60.h"
#include "tlg_game_object016b9958.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_source00e70120.h"
#include "tlg_game_pathstate016cb318.h"
#include "tlg_game_state0134b090.h"
#include "tlg_types.h"

/* derived names: the kind and the size of a command of the queue below,
 * the eight bytes after a command's vptr, copied whole (`movabs rsi,
 * 0x1800000006; mov [rdx+rax+8], rsi` at 0x7aa127, then the vtable at
 * 0x7aa13d) */
struct CommandHeader01388080 { /* derived name */

    CommandHeader01388080(u32 kind, u32 size) : kind(kind), size(size) {}

    u32 kind; /* +0x8 */
    u32 size; /* +0xc */
};

/* derived names: the class whose vtable is at 0x16c7068
 * (config/vtables.base.txt): the root of the commands, the header after
 * its vptr. Its destructor is empty (slot 0 is the empty function at
 * 0x1af750). A command's constructor stores its own vtable right after the
 * header, so this one's store is seen only where a command is copied: the
 * queue's push of a run of commands stores it, then the header, then the
 * next class's (0x136a63c, 0x136a649). */
class Object016c7068 /* derived name */
{
  public:
    explicit Object016c7068(const CommandHeader01388080 &header) : header(header) {}

    /* the kind and the size stored one by one (leaf_00afd820.cpp: two
     * 32-bit stores at 0xafda30 and 0xafda37) */
    Object016c7068(u32 kind, u32 size) : header(kind, size) {}

    virtual ~Object016c7068() {}

  private:
    CommandHeader01388080 header; /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16cae00
 * (config/vtables.derived.base.txt): a command of the queue below, a name at
 * +0x10 after its header. Its complete destructor 0x1388080 stores the
 * vtable and destroys the name; the deleting one 0x13880d0 is the
 * compiler's. Both destructors here are written in the class: the base lays
 * them as one unit emits inline ones it uses, the derived class's pair ahead
 * of this one's (0x1387f60, 0x1387ff0, 0x1388080, 0x13880d0, behind
 * ~Object01387dd0's, all of them FUN_00a092d0's), and a command dropped at the
 * end of its scope releases the name it was given without reading it again
 * (0xa0cd53, 0x75b25d, 0x75b981). A command built in the queue stores its
 * header, this vtable, then its own class's vtable over it. */
class Object01388080 : public Object016c7068 /* derived name */
{
  public:
    Object01388080(const CommandHeader01388080 &header, const Name &name)
        : Object016c7068(header), name(name)
    {
    }

    /* with no name yet, its kind and size stored one by one: a command made
     * on the stack and filled after (0xa0cbc2 to 0xa0cc4d) */
    Object01388080(u32 kind, u32 size) : Object016c7068(kind, size) {}

    virtual ~Object01388080() {}

    Name name; /* +0x10 (derived name) */
};

/* derived names: the class of the vtable at 0x16cdf90, derived from the one
 * above: a second Name at +0x14, in the base's tail padding. Its complete
 * destructor 0x1387f60 releases it, then runs the base's; the deleting one
 * 0x1387ff0 is the compiler's. The command of kind 8, 0x60 bytes, which
 * FUN_00a092d0 queues for a body attached to another (0xa0aba9 to 0xa0acb2):
 * its own name, the other's and its transform relative to the other's. */
class Object016cdf90 : public Object01388080 /* derived name */
{
  public:
    Object016cdf90(const Name &name, const Name &attachedTo, const Matrix01343890 &transform)
        : Object01388080(CommandHeader01388080(8, sizeof(Object016cdf90)), name),
          attachedTo(attachedTo), transform(transform)
    {
    }

    virtual ~Object016cdf90() {}

  private:
    Name attachedTo;          /* +0x14 */
    Matrix01343890 transform; /* +0x20 */
};

static_assert(sizeof(Object016cdf90) == 0x60, "Object016cdf90");

/* derived names: the command of kind 6 the slots 7 of the classes at
 * 0x16add68, 0x16addb8 and 0x16ade08 queue (0x7aa0a0, 0x7abb80, 0x7ac330),
 * whose vtable is at 0x16cb830 (config/vtables.base.txt, from the stores):
 * an object's name and a float at +0x14, zero. Its vtable holds the base's
 * destructors. */
class Object016cb830 : public Object01388080 /* derived name */
{
  public:
    Object016cb830(const Name &name)
        : Object01388080(CommandHeader01388080(6, sizeof(Object016cb830)), name), unknown14(0.0f)
    {
    }

    /* the float given (0x7a98d3: `mov esi, [rbp-0x2c]; mov [rdx+rax+0x14],
     * esi`, the value FUN_007a9800 read from the root object first, copied
     * through an integer register because it is only stored) */
    Object016cb830(const Name &name, float value)
        : Object01388080(CommandHeader01388080(6, sizeof(Object016cb830)), name), unknown14(value)
    {
    }

  private:
    float unknown14; /* +0x14 */
};

/* derived names: the command of kind 9 0x9f5c80 queues, whose vtable is at
 * 0x16cdfb0 (config/vtables.base.txt, from the stores): an object's name.
 * Its vtable holds the base's destructors. */
class Object016cdfb0 : public Object01388080 /* derived name */
{
  public:
    Object016cdfb0(const Name &name)
        : Object01388080(CommandHeader01388080(9, sizeof(Object016cdfb0)), name)
    {
    }
};

/* derived names: the command of kind 7, whose vtable is at 0x16cb870
 * (config/vtables.base.txt, from the stores): the name of a body a force was
 * just given to, queued right after the force's own command (0xa0cc74 to
 * 0xa0cd28 after the wind's; FUN_00a092d0 again after a force field's). Its
 * vtable holds the base's destructors. */
class Object016cb870 : public Object01388080 /* derived name */
{
  public:
    Object016cb870(const Name &name)
        : Object01388080(CommandHeader01388080(7, sizeof(Object016cb870)), name)
    {
    }
};

/* derived names: the command of kind 12 the script function 0xa13d70
 * queues, whose vtable is at 0x16ce130 (config/vtables.base.txt, from the
 * store): an object's name. Its vtable holds the base's destructors. */
class Object016ce130 : public Object01388080 /* derived name */
{
  public:
    Object016ce130(const Name &name)
        : Object01388080(CommandHeader01388080(12, sizeof(Object016ce130)), name)
    {
    }
};

/* derived names: the class whose vtable is at 0x16cb850 (config/vtables.derived.base.txt, stored by
 * FUN_00729190, FUN_00729f90 and FUN_00759ff0): a command with two values of four floats at +0x20
 * and +0x30, 0x40 bytes, 16-byte aligned (the first value is at +0x20 after the name at +0x10, and
 * a run of them is walked in steps of 0x40). The queue's push of a run copies one float by float
 * (FUN_0136a5a0). Its vtable holds the base's destructors. The command of kind 3: a force field's
 * push on the body of that name at a point of the world, both (0, 0, 0, 1) when made (0x14e5420,
 * stored at 0xa0ea51) and set after, as the command of kind 5 below. */
class Object016cb850 : public Object01388080 /* derived name */
{
  public:
    Object016cb850()
        : Object01388080(3, sizeof(Object016cb850)), force(0.0f, 0.0f, 0.0f, 1.0f),
          point(0.0f, 0.0f, 0.0f, 1.0f)
    {
    }

    Float4A force; /* +0x20 (derived name) */
    Float4A point; /* +0x30 (derived name) */
};

/* derived names: the class whose vtable is at 0x16d0040
 * (config/vtables.derived.base.txt, stored by FUN_00a092d0 and FUN_00e79940): a command
 * with two values of four floats at +0x20 and +0x30, 0x40 bytes,
 * 16-byte aligned (the first value is at +0x20 after the name at +0x10, and
 * a run of them is walked in steps of 0x40). The queue's push of a run copies
 * one float by float (FUN_0139bcb0). Its vtable holds the base's
 * destructors. The command of kind 5: a force on the body of that name at a
 * point of the world, both (0, 0, 0, 1) when made (0x14e5420, stored at
 * 0xa0cbf5) and set after. */
class Object016d0040 : public Object01388080 /* derived name */
{
  public:
    Object016d0040()
        : Object01388080(5, sizeof(Object016d0040)), force(0.0f, 0.0f, 0.0f, 1.0f),
          point(0.0f, 0.0f, 0.0f, 1.0f)
    {
    }

    Float4A force; /* +0x20 (derived name) */
    Float4A point; /* +0x30 (derived name) */
};

/* derived names: the class whose vtable is at 0x16cade0 (config/vtables.derived.base.txt, stored by
 * FUN_004a3870, FUN_0072e720, FUN_009ff690 and more): a command with two values of four floats at
 * +0x20 and +0x30 and a 32-bit value at +0x40, 0x50 bytes, 16-byte aligned (the first value is at
 * +0x20 after the name at +0x10, and a run of them is walked in steps of 0x50). The queue's push of
 * a run copies one float by float (FUN_013510e0). Its vtable holds the base's destructors. What the
 * values hold and the constructors are not traced. */
class Object016cade0 : public Object01388080 /* derived name */
{
  private:
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    int unknown40;     /* +0x40 */
};

/* derived names: the command of kind 14 FUN_002d8930 queues, whose vtable is
 * at 0x16c7388 (config/vtables.derived.base.txt): a pointer at +0x10, a
 * 64-bit 1 at +0x18, a name at +0x20 and two ints, 0 and the caller's (one
 * 64-bit store at 0x2d8a23). Its complete destructor 0x134a770 stores the
 * vtable and destroys the name; the deleting one 0x134a7c0 is the
 * compiler's (leaf_0134a770.cpp, the key function's file). */
class Object0134a7c0 : public Object016c7068 /* derived name */
{
  public:
    /* two ints copied whole, as the header is (one 64-bit store each:
     * 0x2d89f4 and 0x2d8a23, `shl r14, 0x20` for the second's value over
     * a zero) */
    struct Pair { /* derived name */
        int first;
        int second;
    };

    Object0134a7c0(const CommandHeader01388080 &header, const Name &name, void *target,
                   const Pair &pair)
        : Object016c7068(header), unknown10(target), unknown18(1), unknown20(name), unknown24(pair)
    {
    }

    virtual ~Object0134a7c0();

  private:
    void *unknown10; /* +0x10 */
    u64 unknown18;   /* +0x18 */
    Name unknown20;  /* +0x20 */
    Pair unknown24;  /* +0x24 */
};

class Owner05943280;  /* tlg_game_block.h */
class Target00cf8210; /* leaf_00cf8210.cpp */

/* derived names: an entry of the queue's array at +0x3c8: slot 9 called on
 * each by FUN_00d8f280, slot 12 with the float at +0x39c by FUN_013a5580,
 * slot 13 with the same by the jobs FUN_00ce1d20 makes, one for each entry
 * whose two words at +0xdc and +0xe0 are 0 (FUN_013b0c40 looks at the first
 * again when it runs) */
class Entry05938c40 /* derived name */
{
  public:
    virtual void slot0();             /* derived name; not traced */
    virtual void slot1();             /* derived name; not traced */
    virtual void slot2();             /* derived name; not traced */
    virtual void slot3();             /* derived name; not traced */
    virtual void slot4();             /* derived name; not traced */
    virtual void slot5();             /* derived name; not traced */
    virtual void slot6();             /* derived name; not traced */
    virtual void slot7();             /* derived name; not traced */
    virtual void slot8();             /* derived name; not traced */
    virtual void slot9();             /* derived name; not traced */
    virtual void slot10();            /* derived name; not traced */
    virtual void slot11();            /* derived name; not traced */
    virtual void slot12(float value); /* derived name */
    virtual void slot13(float value); /* derived name */

    u8 unknown8[0xd0];
    /* +0xd8: the entries of one value in a row share a group; a new value
     * waits for the group before (0xce1dbf to 0xce1ddd) */
    int order;     /* derived name */
    int unknowndc; /* +0xdc */
    int unknowne0; /* +0xe0 */
};

/* derived names: the member at +0xb0 of the object at 0x5938c40: the queue
 * the commands are built in, under the recursive lock at +0x348: the block
 * at +0x388, the bytes used at +0x390 and the block's size at +0x394; each
 * command takes its size rounded up to 16 bytes, and one that does not fit
 * is dropped. Also (leaf_013a5560.cpp) its own heap at +0x368, a mutex at
 * +0x330, slot 12 and the callback at +0x20 given an event built from
 * +0x39c, +0x3b8 and +0x3bc while it has something at +0x268, two lists at
 * +0x270 and +0x288; a reader count at +0x360 (FUN_01331c10, FUN_00b78ae0);
 * the object at +0x370 (FUN_00cf8210) and the entries at +0x3c8, their
 * count at +0x3d0 (FUN_00d8f280, FUN_013a5580) */
struct CommandQueue05938c40 { /* derived name */

    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual int slot2();  /* derived name; 0 fails the set-up (0xc35b07) */
    virtual int slot3();  /* derived name; 0 fails the set-up (0xc362c3) */
    virtual void slot4(); /* derived name; not traced */
    /* slots 5 and 6 (`call [rax+0x28]`, 0xcfe040; `call [rax+0x30]`, 0xcfdec4): a physics mesh's
     * contents loaded and let go (FUN_00e9a5f0 and FUN_00e9a860 of the class over this one). Both
     * sites hand the resource, its pointer at +0x88 and its count at +0x90, and read no answer */
    virtual void slot5(Object016b9b20 *resource, const u8 *data, int count); /* derived name */
    virtual void slot6(Object016b9b20 *resource, const u8 *data, int count); /* derived name */
    virtual void slot7();                     /* derived name; not traced */
    virtual void slot8();                     /* derived name; not traced */
    virtual void slot9();                     /* derived name; not traced */
    virtual void slot10();                    /* derived name; not traced */
    virtual void slot11();                    /* derived name; not traced */
    virtual void slot12(Pass00ce9460 *event); /* derived name */
    virtual void slot13();                    /* derived name; not traced */
    virtual void slot14();                    /* derived name; not traced */
    virtual void slot15();                    /* derived name; not traced */
    /* slot 16 (`call [rax+0x80]`, 0x43facd): a query answered under the readers' count at +0x360;
     * its result not traced */
    virtual void query(Object01345900 *query);
    /* slot 17 (`call [rax+0x88]`, FUN_00502860): a query of the kind the state's int names */
    virtual void query(State0134b090 *state); /* derived name */
    /* slot 18 (`call [rax+0x90]`, 0x133a174): the components a box touches */
    virtual void query(BoxQuery013398d0 *query); /* derived name */
    /* slot 19 (`call [rax+0x98]`, 0x21eb10): the faces of one body a box meets */
    virtual void query(FaceQuery0021e920 *query); /* derived name */
    virtual void slot20();                        /* derived name; not traced */
    /* slot 21 (`call [rax+0xa8]`, 0x135ed76 and 0x723a31): what stands along a path */
    virtual void query(PathState016cb318 *state); /* derived name */

    /* derived names: a reader's place in the count at +0x360 taken and given back. Defined out of
     * line in leaf_01345900.cpp: the base holds no body of either (the link drops unreferenced
     * functions, NOTES round 318B), and FUN_00f51450's loop forms the count's address after every
     * address of its frame (`lea r12, [rax + 0x360]` last in the preheader, 0xf514c9): an address
     * the link's own loop pass hoisted, made by inlining there */
    void lockRead();   /* derived name */
    void unlockRead(); /* derived name */

    /* leaf_013a5560.cpp */
    void passLists(Pass00ce9460 *pass);                 /* derived name */
    void passListsWithMember(const Pass00ce9460 &pass); /* derived name */

    /* a command of class T built from the name at the end of the block
     * when it fits, the bytes used raised after it */
    template <class T> void push(const Name &name)
    {
        u32 end = used + ((sizeof(T) + 15) & ~15);
        if (end < capacity) {
            new (block + used) T(name);
            used = end;
        }
    }

    /* the same for a command built from a name and a float (0x7a9888) */
    template <class T> void push(const Name &name, float value)
    {
        u32 end = used + ((sizeof(T) + 15) & ~15);
        if (end < capacity) {
            new (block + used) T(name, value);
            used = end;
        }
    }

    /* the same for a command built from two names and a transform (0xa0ab83) */
    template <class T>
    void push(const Name &name, const Name &other, const Matrix01343890 &transform)
    {
        u32 end = used + ((sizeof(T) + 15) & ~15);
        if (end < capacity) {
            new (block + used) T(name, other, transform);
            used = end;
        }
    }

    /* a run of commands copied to the end of the block one by one, under
     * the lock, until one does not fit (0x136a5a0: the bytes used kept in a
     * register and stored after each copy, the block and its size read
     * again at each) */
    template <class T> void push(const T *commands, u32 count)
    {
        lock.lock();
        for (u32 i = 0; i < count; ++i) {
            u32 end = used + ((sizeof(T) + 15) & ~15);
            if (end >= capacity)
                break;
            new (block + used) T(commands[i]);
            used = end;
        }
        lock.unlock();
    }

    /* +0x8 and +0x10: FUN_00a04750 and FUN_00a036a0, set by the start
     * (0x1db034, 0x1db046); each reads one record (its first argument, a
     * Record008e3510 by the two objects at +0x0 and +0x8). Who calls them is
     * not read: the names are derived from the order alone */
    void (*recordCallback)(const Record008e3510 *record);       /* derived name */
    void (*secondRecordCallback)(const Record008e3510 *record); /* derived name */
    u8 unknown18[0x8];
    void (*callback)(Pass00ce9460 *event); /* +0x20 */
    /* +0x28: FUN_00a10a30, set by the start behind the one above (0x1d6d8b).
     * It reads no argument in its first 45 instructions (0xa10a30 to
     * 0xa10b07): its type is inferred from its neighbour's */
    void (*secondCallback)(Pass00ce9460 *event); /* derived name */
    /* +0x30 to +0x10f: the lists FUN_00ce2500 takes a component into by
     * its physicsType at +0x50 (the jump table at 0x1559a88): 0 and 1 (1:
     * the overlap sensors) +0x30, 2 (the character proxies) +0x68, 7
     * (Object016d1ca0) +0xa0 and 4 (the constraints) +0xd8 */
    ObjectList00ce2900<PhysicsExt> objects30;               /* +0x30 */
    ObjectList00ce2900<CharacterProxyExt> characterProxies; /* +0x68 */
    ObjectList00ce2900<PhysicsExt> objectsa0;               /* +0xa0 */
    ObjectList00ce2900<PhysicsExt> constraints;             /* +0xd8 */
    u8 unknown110[0x150];
    /* +0x260: the PhysicsWorldExt (physicsType 6), put in by
     * compare-and-swap (0xce2680 to 0xce2692) */
    Ref00503fb0<Object016b9958> physicsWorld;
    /* +0x268: the physics record the bodies are made in (slot 15 of the
     * object at +0x370 is handed it, 0xce519a) */
    Record00eb2af0 *unknown268;
    List00ce9460<Element00ce9460> list270; /* +0x270 */
    u8 unknown280[0x8];
    List00ce9460<Element00ce9460> list288; /* +0x288 */
    u8 unknown298[0x50];
    /* +0x2e8: the objects slot 9 of the object at +0x370 made for the
     * motors of the list at +0x1d0 (FUN_00ce4970 appends each under the
     * list's lock, 0xce4a63 to 0xce4bff) */
    Array01343a80<Object00cef280 *> motorObjects; /* derived name */
    u8 unknown300[0x18];
    /* +0x318: the bodies slot 15 of the object at +0x370 made for the
     * components FUN_00ce50e0 is given (each appended under the list's
     * lock, 0xce51c8 to 0xce536c) */
    Array01343a80<Object00cef230 *> bodies; /* derived name */
    Mutex013847e0 mutex;                    /* +0x330 */
    RecursiveLock05945a38 lock;             /* +0x348 */
    /* +0x360: taken as a reader (FUN_01331c10), taken back to 0 by
     * compare-and-swap (0xce1674) */
    ReadLock01331c10 readers;
    u8 unknown364[0x4];
    Owner05943280 *heap;        /* +0x368 */
    Target00cf8210 *unknown370; /* +0x370: slot 18 called by FUN_00cf8210 */
    u8 unknown378[0x10];
    u8 *block;    /* +0x388 */
    u32 used;     /* +0x390 */
    u32 capacity; /* +0x394 */
    u8 unknown398[0x4];
    float unknown39c; /* +0x39c */
    u8 unknown3a0[0x14];
    int unknown3b4; /* +0x3b4 */
    int unknown3b8; /* +0x3b8 */
    int unknown3bc; /* +0x3bc */
    u8 unknown3c0[0x8];
    Entry05938c40 **entries; /* +0x3c8 */
    u32 count;               /* +0x3d0 */
};

/* derived names: the object at +0x108 of the one below, as far as the lock
 * its readers take (the script C functions "UpdateWorldTransform" and
 * "LuaBindings::UpdateTransform", 0xe6d420 and 0xe75e40): a thread that is
 * not the writer at +0x248 takes a reader's place in the count at +0x23c
 * (FUN_01331c10) and gives it back with an atomic decrement; the writers'
 * count is at +0x240. A writer takes the registry's recursive lock and then
 * this one (FUN_00d8f040: the writer exchanged in from null unless it is the
 * calling thread, one more level in the writers' count, and at the first
 * level the readers' count exchanged from 0 to 0x10000); the unlock is
 * inline at every site (0xb452fa, 0xe87b05): the last level clears the
 * writer and empties the readers' count by compare-and-swap, then the
 * registry's lock is given back. The rest is not traced. */
struct World05938c40;

struct World05938c40_2e0; /* derived name: the object at +0x2e0 of the world, not traced */

void FUN_00d8f040(World05938c40 *world); /* derived name: lockWrite() */

/* derived names: an entry of the world's array at +0x8338, 24 bytes (`lea
 * rcx, [r14 + r14*2]` over 8-byte steps, 0xc5709b): a pair of references
 * (its destructor FUN_01367090) and an int, appended by FUN_00c56e70; its
 * reader not traced */
struct Event00c56e70 {   /* derived name */
    Object01367090 pair; /* +0x0 */
    int kind;            /* +0x10 */
};

extern Type00503fb0 *D_598a9f0; /* derived name: the type registered as World */

/* The registrations name the class World (type 0x598a9f0, 0x8360 bytes,
 * parent Entity: FUN_00e10cd0, 0xe47511) and its fields Camera +0x2c8,
 * Light +0x2d0, Environment +0x2e0 and +0x2e8, ForceEmitter +0x2b0 and
 * references +0x308; the world is passed straight in as an entity (the
 * parent of FUN_00c55dd0, 0xe75aaf..0xe75ac5). */
struct World05938c40 : public Object016b85e0 { /* derived name */

    /* the world of a name, made unless there is one (FUN_00cbc5a0), the type
     * read once the name is there (0xc33061) */
    static World05938c40 *find(Object05945a38 *owner, const Name &name) /* derived name */
    {
        return static_cast<World05938c40 *>(FUN_00cbc5a0(owner, D_598a9f0, name, 0));
    }

    void lockWrite() /* derived name */
    {
        FUN_00d8f040(this);
    }

    /* the focus set by compare-and-swap (FUN_00612db0: the node loaded
     * before the member's address, in each arm of its state test) */
    void setFocus(Object016b85e0 *node) /* derived name */
    {
        Camera.set(node);
    }

    /* the world's own level given back, the registry's lock kept */
    void releaseWrite() /* derived name */
    {
        if (__sync_fetch_and_sub(&writers, 1) == 1) {
            writer = 0;
            int count;
            do
                count = readers.count;
            while (compareAndSwap(&readers.count, count, 0) != count);
        }
    }

    void unlockWrite() /* derived name */
    {
        releaseWrite();
        D_5945a38->lock201028.unlock();
    }

    void lockRead() /* derived name */
    {
        if (scePthreadSelf() != writer)
            FUN_01331c10(&readers);
    }

    void unlockRead() /* derived name */
    {
        if (scePthreadSelf() != writer)
            __sync_fetch_and_sub(&readers.count, 1);
    }

    u32 unknown238;           /* +0x238: not traced */
    ReadLock01331c10 readers; /* +0x23c */
    int writers;              /* +0x240 */
    pthread_t writer;         /* +0x248 */
    u8 unknown250[0x78];
    /* +0x2c8: a node set by compare-and-swap when a state machine changes
     * state (FUN_00612db0) */
    AtomicRef0045c470<Object016b9108> Camera;
    u8 Light[0x8]; /* +0x2d0: not traced */
    /* +0x2d8: a counted reference emptied by compare-and-swap when it holds
     * the camera's node (FUN_0060d9d0, 0x60da10). The sound manager's
     * FUN_00eb6be0 takes it as the listener where the emitter and the
     * manager name none, and reads the listener's word at +0x48 through it
     * with no adjustment (0xeb6dbd to 0xeb6ddb): a SoundListenerExt at its
     * declaration (round 2536E; no other unit of src/game names the
     * member) */
    AtomicRef0045c470<SoundListenerExt> camera2d8;
    /* +0x2e0: an object whose +0x2b0 holds a record with an int at +0x268
     * (the slot at 0x16b4730 stores AnimationCamera's +0x198 there,
     * 0xafcf47) and a counted reference at +0x100 (0x1b44c3); read through
     * the world by 0x611fe0, 0xafc810, 0xbd5b70, 0xd27690, 0xd34e50 and
     * 0xebbba0 too, which read +0x2e8 to +0x2f8 as well: the object goes on
     * past this field; not traced */
    World05938c40_2e0 *Environment;
    u8 unknown2e8[0x20]; /* +0x2e8: registered "Environment" too; not traced */
    /* +0x308: "references": counted references to the objects handed to the
     * world under the array's lock (FUN_013bbee0, the lock word at +0x31c,
     * 0x13bbf11) */
    Array01343a80<Ref00503fb0<Object016b9108>> references;
    /* +0x320: what the world's own pass and those of its trees add up to
     * (FUN_00d8d490: stored at 0xd8d7d6, added to at 0xd8dc49 and by its jobs) */
    int updated;        /* derived name */
    u8 unknown324[0x4]; /* +0x324: not traced */
    /* +0x328: the components handed over to be dropped (FUN_01370460 puts them in) */
    RefTable016bae90 table328;
    /* +0x8338: the entries FUN_00c56e70 appends under the array's lock
     * (+0x834c, 0xc56ec2) */
    Array01343a80<Event00c56e70> events;
    /* +0x8350: set, the ring takes nothing (0x1370482) */
    int unknown8350;
    u8 unknown8354[0xc];
};

static_assert(offsetof(World05938c40, readers) == 0x23c &&
                  offsetof(World05938c40, camera2d8) == 0x2d8 &&
                  offsetof(World05938c40, Environment) == 0x2e0 &&
                  offsetof(World05938c40, references) == 0x308,
              "World05938c40::references");

struct lua_State;

/* derived names: the script functions' registry at +0x40 of the game
 * (Object016b89c8: FUN_00c32940 stores its vtable at 0xc331a0 and the object
 * at +0x40 at 0xc334a5; FUN_00c87e30 registers one in it, FUN_008191e0): a
 * C function registered under its name with its description, or none (null:
 * FUN_00a27090's nine); returns 1 (leaf_00c87e30.cpp) */
int FUN_00c87e30(Object016b89c8 *functions, const char *name, int (*function)(lua_State *),
                 const char *description); /* derived name */

/* derived name: a script global cleared in the registry: nil stored under
 * its name once there is a script thread (leaf_00c89a10.cpp) */
void FUN_00c89a10(Object016b89c8 *registry, const char *name);

/* derived name: the links between objects by name, the dispatcher of
 * three-name messages (FUN_00c63970 takes a link out, tlg_game_links00c63970.h;
 * FUN_00c644d0 hands a message to the receivers of its first two names,
 * tlg_game_dispatcher00c644d0.h; the pointer at 0x59396d0 holds one too) */
class Dispatcher00c644d0;

/* derived names: the file system the game reads through (+0x28; FUN_00c32940
 * stores the object FUN_00c63220 makes there, 0xc34d86): its slots as
 * CreateBlob (0xb98790) and FileBuffer00d45610 call them: a whole file read
 * into a block (slot 2), and the lock taken around a load (slots 23 and 24);
 * slots 5, 6, 10, 11, 18 and 21 as FUN_00d44e50 calls them and FUN_00e5c990's
 * class (0x16bdc70) and Object00e5b7e0 answer them */
class FileSystem05938c40 /* derived name */
{
  public:
    virtual ~FileSystem05938c40() {} /* slots 0 and 1: 0xe5d180 and 0xe5d2b0 in the class made */

    virtual char *readFile(const char *path, u32 *size);          /* slot 2, derived name */
    virtual void *open(const char *name, int mode);               /* slot 3 */
    virtual void close(void *file);                               /* slot 4 */
    virtual void remove(const char *path);                        /* slot 5, derived name */
    virtual int exists(const char *path);                         /* slot 6, derived name */
    virtual u64 size(void *file);                                 /* slot 7 */
    virtual void slot8();                                         /* not traced */
    virtual void slot9();                                         /* not traced */
    virtual int record(const char *path, Record00e5b7e0 *record); /* slot 10, derived name */
    virtual int setTimes(const char *path, time_t accessed,
                         time_t modified);                        /* slot 11, derived name */
    virtual void slot12();                                        /* not traced */
    virtual void slot13();                                        /* not traced */
    virtual void read(void *file, void *buffer, u64 size);        /* slot 14 */
    virtual void slot15();                                        /* not traced */
    virtual void slot16();                                        /* not traced */
    virtual void slot17();                                        /* not traced */
    virtual void write(void *file, const void *bytes, u64 count); /* slot 18, derived name */
    virtual void slot19();                                        /* not traced */
    virtual void slot20();                                        /* not traced */
    virtual int makeDirectories(const char *path, int flags);     /* slot 21, derived name */
    virtual void slot22();                                        /* not traced */
    virtual void lock();                                          /* slot 23, derived name */
    virtual void unlock();                                        /* slot 24, derived name */
};

struct Table00ca41c0; /* tlg_game_table00ca41c0.h */

/* derived name: what the game holds at +0x48, to which a buffer object's
 * object at +0x38 is handed back (Object016ba268's destructor, FUN_00d66530,
 * FUN_00d51e60); not traced */
struct Holder0139d9f0;

/* derived name: the object handed back to the holder (0x139d9f0, not
 * written) */
void FUN_0139d9f0(Holder0139d9f0 *holder, void *object);

/* derived names: the object the pointer at 0x5938c40 holds, as far as the
 * file system at +0x28, the script functions at +0x40, the queue at +0xb0 and the world at +0x108
 * (handed to FUN_00c55dd0 by FUN_0082de00), with the links at +0xd0,
 * the content chunks at +0xf58 and a word at +0xf80 */
/* the class of the object it holds at +0x30: the registered Texture
 * (FUN_00c2a730 keeps it in RainEffect's counted reference to a Texture,
 * leaf_00c2cef0.cpp; FUN_00c68570 sets a reference to it, `cmp rcx, rbx` at
 * 0xc68664, the new pointer first) */
class Object00d6eeb0; /* tlg_game_object00d6eeb0.h */

/* the class of the object it holds at +0x20, the default of FUN_00c69e10's
 * slots: a buffer object (tlg_game_object016baa48.h; FUN_00d51e60, FUN_00d4ece0
 * and FUN_00d4db60 hand FUN_00c69e10 the object FUN_00cbc5a0 makes with the
 * buffer type D_5949608), one over the slots' references (`cmp rcx, rbx` at
 * 0xc69f24, the new pointer first) */
class Object016baa48;

/* derived names: a game command, its name first, in the list of its bucket
 * (+0x18), and what runs it (slot 2 given the command's whole text,
 * returning nonzero when it was run) */
class Command05938c40 /* derived name */
{
  public:
    /* slots 0 and 1: empty (0x1af750 and 0x21a00 in the vtable at
     * 0x16d1dc0, tlg_game_object016d1dc0.h) */
    virtual ~Command05938c40() {}

    virtual int run(const char *command); /* derived name */
};

/* derived names: the game's commands by name: the locked table of 64
 * buckets (the count at +0x208, 0x13a2ca3); its find is FUN_013a2c70
 * (leaf_013a2c70.cpp) */
class Commands05938c40 : public Table00205f60<Command05938c40 *, 64> /* derived name */
{
};

/* derived names: the default textures, one object of the resource manager's
 * at its +0x30: FUN_00c32940 keeps its address (`lea` at 0xc340a8, spilled at
 * 0xc34834) to read them by, and its constructor clears it whole, 0x60 bytes
 * at 0xc32b34 to 0xc32b3e, before the five references in front of it
 * (0xc32b43, 0xc32b47) */
struct DefaultTextures05938c40 {                        /* derived name */
    AtomicRef0045c470<Object00d6eeb0> whiteTexture;     /* +0x0: "_white_texture" */
    AtomicRef0045c470<Object00d6eeb0> blackTexture;     /* +0x8: "_black_texture" */
    AtomicRef0045c470<Object00d6eeb0> grayTexture;      /* +0x10: "_gray_texture" */
    AtomicRef0045c470<Object00d6eeb0> nonmetalSpecular; /* +0x18: "_nonmetal_specular" */
    AtomicRef0045c470<Object00d6eeb0> normalTexture;    /* +0x20: "_normal_texture" */
    AtomicRef0045c470<Object00d6eeb0> errorTexture;     /* +0x28: "_error_texture" */
    AtomicRef0045c470<Object00d6eeb0> clutTexture;      /* +0x30: "_default_clut" */
    AtomicRef0045c470<Object00d6eeb0> black3d;          /* +0x38: "system/textures/black_3d" */
    AtomicRef0045c470<Object00d6eeb0> whiteCube;        /* +0x40: "../cubes/white_cube_128" */
    AtomicRef0045c470<Object00d6eeb0> lightProbe;       /* +0x48: "../cubes/default_lightprobe" */
    /* +0x50: the dummy textures of the global illumination, appended by
     * FUN_008a8de0; its lock at +0x64 */
    RefArray0134f620<Object00d6eeb0> dummies; /* derived name */
};

struct Member05938c40_38;

/* derived name: loads a file into an object, or into one made under the name
 * when none is given, and returns the object: the one type of the three
 * FUN_00c32940 registers, as FUN_00d44120 calls them (0xd448fe to 0xd4491e:
 * the object, the name by address, the path's text and its own flags) */
typedef Object016b9108 *(*Load00d43e50)(Object016b9108 *object, const Name &name, const char *path,
                                        u32 flags);

/* derived names: a named callback with an int: what loads a kind of file, by
 * its extension (FUN_00c32940 registers three, "json" with 1 the first,
 * 0xc33b1f to 0xc33b6b; FUN_00c83870 FUN_00c86230 under "lua" with 3, at
 * 0xc84586) */
struct Callback00d43e50 {  /* derived name */
    const char *name;      /* +0x0 */
    int kind;              /* +0x8 */
    Load00d43e50 function; /* +0x10 */
};

/* registers a callback unless one of the same name is there
 * (leaf_00d43e50.cpp) */
void FUN_00d43e50(Member05938c40_38 *self, const char *name, int kind,
                  Load00d43e50 function); /* derived name */

/* derived name: the object of a name loaded by the loader of its file's kind
 * into `found`; not 0 when it was found or made (2,563 bytes, not written) */
int FUN_00d44120(Member05938c40_38 *manager, Object016b9108 **found, const Name &name, int mode);

/* derived names: the resource manager the game holds at +0x38 (its mutex is
 * "resmgrMutex", 0xc32c95): the default objects, counted references that
 * FUN_00c32940 sets by exchange to an object made under each name, which
 * names the member (0xc33fff to 0xc34364 the six textures, 0xc3466f the
 * colour table, 0xc34781 to 0xc34c8c the first five, 0xc35050 to 0xc35378
 * the three loaded by their paths), and a loader
 * at +0xf8 handed to FUN_00e96620 (0xe70094), the int at +0x100 set before
 * each request (0xe70072) */
struct Member05938c40_38 { /* derived name */

    /* in line in FUN_00c32940 (0xc32b22 to 0xc32cc1): the members, the
     * loader's fields cleared, the mutex made ("resmgrMutex") */
    Member05938c40_38()
    {
        unknownb0 = 0;
        source = 0;
        unknownc0 = 0;
        loader = 0;
        requested = 0;
        unknown104 = 0;
        unknown108 = 0;
        flags = 0;
        unknown118[0] = 0;
        unknown118[1] = 0;
        flags = 0;
        unknown110 = 1;
        unknown128 = 0;
        mutex.create("resmgrMutex");
    }

    /* the texture of a name, the white one when there is none (in line at
     * six places in FUN_00c32940, the first at 0xc34fcd to 0xc35054, by the
     * link; defined in leaf_00d43e50.cpp) */
    Object016b9108 *texture(const Name &name); /* derived name */

    /* the object of a name into `object`: the one that has the name already,
     * when this thread may use it, else the one loaded for it; false when
     * there is none (texture's own part: its local's slot is given up before
     * the white texture is read, so 0xc35561 tests the pointer again) */
    bool find(const Name &name, Object016b9108 *&object); /* derived name */

    /* a request for the resource a name names, the flag set first */
    Request00e96620 *request(const Name &name, RequestDone00e96620 done, void *argument,
                             int unknown, int second) /* derived name */
    {
        requested = 1;
        return FUN_00e96620(loader, name, done, argument, unknown, second);
    }

    /* the same by the name's text: the name made before the flag is set and
     * released on return, before the caller goes on (0xe7006f to 0xe700c8) */
    Request00e96620 *request(const char *name, RequestDone00e96620 done, void *argument,
                             int unknown, int second) /* derived name */
    {
        return request(Name(Name::intern(name)), done, argument, unknown, second);
    }

    AtomicRef0045c470<Object016b9108> material;           /* +0x0: "_default_material" */
    AtomicRef0045c470<Object016b9108> colorMaterial;      /* +0x8: "_color_material" */
    AtomicRef0045c470<Object016b9108> materialDefinition; /* +0x10: "_default_matdef" */
    AtomicRef0045c470<Object016b9108> extraMaterialData;  /* +0x18: "_default_exmatdata" */
    AtomicRef0045c470<Object016baa48> streamBuffer;       /* +0x20: "_null_streambuf" */
    /* +0x28: what the manager receives its messages by (0xc34d86, linked under
     * two names); not set by the constructor */
    Object016bdb18 *links;                     /* derived name */
    DefaultTextures05938c40 textures;          /* +0x30 */
    Mutex013847e0 mutex;                       /* +0x98: "resmgrMutex" */
    void *unknownb0;                           /* +0xb0 */
    Source00e70120 *source;                    /* +0xb8: derived name */
    void *unknownc0;                           /* +0xc0 */
    Array01343a80<Callback00d43e50> callbacks; /* +0xc8: FUN_00d43e50's */
    Array01343a80<void *> arraye0;             /* +0xe0: not traced */
    Loader013b7c50 *loader;                    /* +0xf8: handed to FUN_00e96620 (0xb73dd2) */
    int requested;  /* +0x100: 1 before each request (0xb73dc8, 0xb73866) */
    int unknown104; /* +0x104 */
    int unknown108; /* +0x108 */
    /* +0x10c: volatile: flags other threads change: FUN_00d44120 sets and
     * clears them with locked instructions (`lock and` at 0xd441fe, `lock or`
     * at 0xd4422d) and reads them again after each sleep until bit 2 is set
     * (0xd44256) */
    volatile int flags;  /* derived name */
    int unknown110;      /* +0x110: 1 from the constructor */
    void *unknown118[2]; /* +0x118 */
    void *unknown128;    /* +0x128 */
    u8 unknown130[0x8];
};

static_assert(offsetof(Member05938c40_38, textures) == 0x30 &&
                  offsetof(Member05938c40_38, loader) == 0xf8,
              "Member05938c40_38");

/* derived name: the object at +0xf70 of the game object: its string at
 * +0x8 is the directory word FUN_002034c0 puts lower-cased after "game_" */
struct Trophies00cb5f90; /* derived name: what the game object holds at +0xf68 */
struct Pool00cb5ce0;     /* tlg_game_module00cb57e0.h */

struct Object05938c40_f70 { /* derived name */
    int region;          /* +0x0: which of the title's secrets is in use (0xc36495); derived name */
    int language;        /* +0x4: the index of the save's texts (0xd45c74); derived name */
    const char *string8; /* +0x8 */
    const char *string10; /* +0x10: the title's id, "<it>_00" for the trophies (0xc339d7) */
    u8 unknown18[0x10];
    int unknown28; /* +0x28: 1 has the game's +0x1cc set (0xc367da) */
    int unknown2c; /* +0x2c: handed to the two pads' constructor (0xc32ed9) */
};

class Object016b7c28; /* tlg_game_object016b7c28.h */
class Object00d1da30; /* tlg_game_object016ba058.h */

/* derived name: the world's write lock held for a scope: the constructor
 * takes it (World05938c40::lockWrite) and the destructor gives it back
 * (unlockWrite), both out of line (func_00d8f040.cpp) and inlined by the
 * link, which keeps no copy of either. From the bytes: FUN_00c57220,
 * FUN_00c572d0, FUN_00c57940 and FUN_00c5a160 end in the registry's unlock,
 * and each calls it and returns (`call 0x14b0568; pop; ret`) where a
 * sibling call would do. Only the unit's own optimiser marks sibling calls
 * (TailCallElim; the link's pipeline has none) and it marks none after a
 * local's address has left the function, so each had a local handed by
 * address to a function the unit did not see, and the local is gone after
 * the link: an object with nothing in it. FUN_00516350 and FUN_00e87a90,
 * written with it from the first, are equal (the latter holds
 * FUN_00c5a160's body, its unlock a call before a jump to the end).
 *
 * OPEN (round 475E): two forms of the lock. The helpers that take a child
 * out under it inside a destructor (removeLocked of leaf_00b45280.cpp,
 * leaf_00685840.cpp, leaf_00b554d0.cpp and leaf_00ccd4f0.cpp) call
 * lockWrite() and unlockWrite() directly: FUN_00b45280 and FUN_00685840
 * end in a sibling call after the unlock (`jmp 0x83df00`), so no local of
 * theirs had left the function at the unit stage; with this object in the
 * helper both lose the jump (measured: 155 of 162 and 96 of 101). Either
 * the removal under the lock is one out-of-line function of the node in a
 * unit that does not see this object's members, or those sites lock by
 * hand. Not decided by the bytes written so far. */
struct WorldWriteLock05938c40 { /* derived name */
    WorldWriteLock05938c40();
    ~WorldWriteLock05938c40();
};

/* the game object over the parts above (Object013b3a80) */
#include "tlg_game_object013b3a80.h"

#endif
