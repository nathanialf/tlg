/* src/include/tlg_game_object01388080.h: the commands of the queue at +0xb0
 * of the object the pointer at 0x5938c40 holds, and the queue (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01388080_H
#define TLG_GAME_OBJECT01388080_H

#include <new>
#include <stddef.h>

#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_readlock.h"
#include "tlg_game_mutex.h"
#include "tlg_game_task00ce9460.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016b9a08.h"
#include "tlg_game_emitters05938c40.h"
#include "tlg_game_list00d62e30.h"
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
 * compiler's. A command built in the queue stores its header, this vtable,
 * then its own class's vtable over it. */
class Object01388080 : public Object016c7068 /* derived name */
{
  public:
    Object01388080(const CommandHeader01388080 &header, const Name &name)
        : Object016c7068(header), unknown10(name)
    {
    }

    virtual ~Object01388080();

  private:
    Name unknown10; /* +0x10 */
};

/* derived names: the class of the vtable at 0x16cdf90, derived from the one
 * above: a second Name at +0x14, in the base's tail padding. Its complete
 * destructor 0x1387f60 releases it, then runs the base's; the deleting one
 * 0x1387ff0 is the compiler's. */
class Object016cdf90 : public Object01388080 /* derived name */
{
  public:
    virtual ~Object016cdf90();

  private:
    Name unknown14; /* +0x14 */
};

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

/* derived names: the class whose vtable is at 0x16cb850
 * (config/vtables.derived.base.txt, stored by FUN_00729190, FUN_00729f90 and FUN_00759ff0): a command
 * with two values of four floats at +0x20 and +0x30, 0x40 bytes,
 * 16-byte aligned (the first value is at +0x20 after the name at +0x10, and
 * a run of them is walked in steps of 0x40). The queue's push of a run copies
 * one float by float (FUN_0136a5a0). Its vtable holds the base's
 * destructors. What the values hold and the constructors are not traced. */
class Object016cb850 : public Object01388080 /* derived name */
{
  private:
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
};

/* derived names: the class whose vtable is at 0x16d0040
 * (config/vtables.derived.base.txt, stored by FUN_00a092d0 and FUN_00e79940): a command
 * with two values of four floats at +0x20 and +0x30, 0x40 bytes,
 * 16-byte aligned (the first value is at +0x20 after the name at +0x10, and
 * a run of them is walked in steps of 0x40). The queue's push of a run copies
 * one float by float (FUN_0139bcb0). Its vtable holds the base's
 * destructors. What the values hold and the constructors are not traced. */
class Object016d0040 : public Object01388080 /* derived name */
{
  private:
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
};

/* derived names: the class whose vtable is at 0x16cade0
 * (config/vtables.derived.base.txt, stored by FUN_004a3870, FUN_0072e720, FUN_009ff690 and more): a command
 * with two values of four floats at +0x20 and +0x30 and a 32-bit value at +0x40, 0x50 bytes,
 * 16-byte aligned (the first value is at +0x20 after the name at +0x10, and
 * a run of them is walked in steps of 0x50). The queue's push of a run copies
 * one float by float (FUN_013510e0). Its vtable holds the base's
 * destructors. What the values hold and the constructors are not traced. */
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
 * each by FUN_00d8f280, slot 12 with the float at +0x39c by FUN_013a5580 */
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

    virtual void slot0();                     /* derived name; not traced */
    virtual void slot1();                     /* derived name; not traced */
    virtual void slot2();                     /* derived name; not traced */
    virtual void slot3();                     /* derived name; not traced */
    virtual void slot4();                     /* derived name; not traced */
    virtual void slot5();                     /* derived name; not traced */
    virtual void slot6();                     /* derived name; not traced */
    virtual void slot7();                     /* derived name; not traced */
    virtual void slot8();                     /* derived name; not traced */
    virtual void slot9();                     /* derived name; not traced */
    virtual void slot10();                    /* derived name; not traced */
    virtual void slot11();                    /* derived name; not traced */
    virtual void slot12(Pass00ce9460 *event); /* derived name */
    virtual void slot13();                    /* derived name; not traced */
    virtual void slot14();                    /* derived name; not traced */
    virtual void slot15();                    /* derived name; not traced */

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

    u8 unknown8[0x18];
    void (*callback)(Pass00ce9460 *event); /* +0x20 */
    u8 unknown28[0x240];
    void *unknown268;     /* +0x268 */
    List00ce9460 list270; /* +0x270 */
    u8 unknown280[0x8];
    List00ce9460 list288; /* +0x288 */
    u8 unknown298[0x98];
    Mutex013847e0 mutex;        /* +0x330 */
    RecursiveLock05945a38 lock; /* +0x348 */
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

/* The registrations name the class World (type 0x598a9f0, 0x8360 bytes,
 * parent Entity: FUN_00e10cd0, 0xe47511) and its fields Camera +0x2c8,
 * Light +0x2d0, Environment +0x2e0 and +0x2e8, ForceEmitter +0x2b0 and
 * references +0x308; the world is passed straight in as an entity (the
 * parent of FUN_00c55dd0, 0xe75aaf..0xe75ac5). */
struct World05938c40 : public Object016b85e0 { /* derived name */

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
     * the camera's node (FUN_0060d9d0, 0x60da10) */
    AtomicRef0045c470<Object016b9108> camera2d8;
    /* +0x2e0: an object whose +0x2b0 holds a record with an int at +0x268
     * (the slot at 0x16b4730 stores AnimationCamera's +0x198 there,
     * 0xafcf47) and a counted reference at +0x100 (0x1b44c3); read through
     * the world by 0x611fe0, 0xafc810, 0xbd5b70, 0xd27690, 0xd34e50 and
     * 0xebbba0 too, which read +0x2e8 to +0x2f8 as well: the object goes on
     * past this field; not traced */
    World05938c40_2e0 *Environment;
};

static_assert(offsetof(World05938c40, readers) == 0x23c &&
                  offsetof(World05938c40, camera2d8) == 0x2d8 &&
                  offsetof(World05938c40, Environment) == 0x2e0,
              "World05938c40::Environment");

/* derived name: the script C functions' registry (FUN_00c87e30 registers
 * one in it, FUN_008191e0) */
struct ScriptFunctions05938c40; /* derived name */

struct lua_State;

/* derived names: the script functions' registry at +0x40 of the object the
 * pointer at 0x5938c40 holds: a C function registered under its name with
 * its description, or none (null: FUN_00a27090's nine); returns 1
 * (leaf_00c87e30.cpp) */
int FUN_00c87e30(ScriptFunctions05938c40 *functions, const char *name, int (*function)(lua_State *),
                 const char *description); /* derived name */

/* derived name: a script global cleared in the registry: nil stored under
 * its name once there is a script thread (leaf_00c89a10.cpp) */
void FUN_00c89a10(ScriptFunctions05938c40 *registry, const char *name);

/* derived name: the links between objects by name, the dispatcher of
 * three-name messages (FUN_00c63970 takes a link out, tlg_game_links00c63970.h;
 * FUN_00c644d0 hands a message to the receivers of its first two names,
 * tlg_game_dispatcher00c644d0.h; the pointer at 0x59396d0 holds one too) */
class Dispatcher00c644d0;

/* derived names: the flags of the game's content chunks, whether each is
 * there yet, one byte each from +0x14 (the file system's slot 29, 0xe5f590,
 * mounts an archive only once its chunk is) */
struct Chunks05938c40 { /* derived name */
    u8 unknown0[0x14];
    bool present[1]; /* +0x14; its extent not traced */
};

/* derived names: the file system the game reads through (+0x28): its
 * slots as CreateBlob (0xb98790) calls them */
class FileSystem05938c40 /* derived name */
{
  public:
    virtual void slot0();                                  /* not traced */
    virtual void slot1();                                  /* not traced */
    virtual void slot2();                                  /* not traced */
    virtual void *open(const char *name, int mode);        /* slot 3 */
    virtual void close(void *file);                        /* slot 4 */
    virtual void slot5();                                  /* not traced */
    virtual void slot6();                                  /* not traced */
    virtual u32 size(void *file);                          /* slot 7 */
    virtual void slot8();                                  /* not traced */
    virtual void slot9();                                  /* not traced */
    virtual void slot10();                                 /* not traced */
    virtual void slot11();                                 /* not traced */
    virtual void slot12();                                 /* not traced */
    virtual void slot13();                                 /* not traced */
    virtual void read(void *file, void *buffer, u64 size); /* slot 14 */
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

/* derived names: the classes of the objects it holds at +0x38 and +0x50,
 * each over the root (FUN_00c92730 sets counted references to them, `cmp
 * rcx, rbx` after each exchange, the new pointer first); not traced */
struct Object05938c40_38_38 : Object016b9108 {};

struct Object05938c40_38_50 : Object016b9108 {};

/* derived names: a game command, its name first, in the list of its bucket
 * (+0x18), and what runs it (slot 2 given the command's whole text,
 * returning nonzero when it was run) */
class Command05938c40 /* derived name */
{
  public:
    virtual void slot0();                 /* derived name; not traced */
    virtual void slot1();                 /* derived name; not traced */
    virtual int run(const char *command); /* derived name */
};

struct CommandEntry05938c40 { /* derived name */
    const char *name;
    u8 unknown8[0x10];
    CommandEntry05938c40 *next; /* +0x18 */
};

/* derived names: the game's commands, 64 buckets by the name's lookup3
 * hash (FUN_013a2c70 finds one), the count at +0x208 */
struct Commands05938c40 { /* derived name */
    u8 unknown0[0x8];
    CommandEntry05938c40 *buckets[64]; /* +0x8 */
    int count;                         /* +0x208 */
};

/* derived name: the command of a name, false without one */
int FUN_013a2c70(Commands05938c40 *commands, const char *name, Command05938c40 **command);

/* derived names: what the game holds at +0x38 */
struct Object05938c40_38 { /* derived name */
    u8 unknown0[0x20];
    Object016baa48 *unknown20; /* +0x20 */
    u8 unknown28[0x8];
    Object00d6eeb0 *unknown30;       /* +0x30 */
    Object05938c40_38_38 *unknown38; /* +0x38 */
    Object016b9108 *unknown40;       /* +0x40: compared with a texture by FUN_00df21c0 */
    u8 unknown48[0x8];
    Object05938c40_38_50 *unknown50; /* +0x50 */
};

/* derived name: the object at +0xf70 of the game object: its string at
 * +0x8 is the directory word FUN_002034c0 puts lower-cased after "game_" */
struct Trophies00cb5f90; /* derived name: what the game object holds at +0xf68 */
struct Pool00cb5ce0;     /* tlg_game_module00cb57e0.h */

struct Object05938c40_f70 { /* derived name */
    u8 unknown0[0x8];
    const char *string8; /* +0x8 */
};

class Object016b7c28;  /* tlg_game_object016b7c28.h */
struct Object00d1da80; /* leaf_00d1da80.cpp */

/* derived name: a view of the game, its holder handed by address to
 * FUN_00c20c00 (tlg_game_view01336680.h); the game keeps six of them
 * (Object05938c40's views) */
struct View01336680 { /* derived name */
    u8 unknown0[0x31e30];
    Object00c20c00 holder31e30; /* +0x31e30: handed by address to FUN_00c20c00 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    FileSystem05938c40 *fileSystem; /* +0x28 */
    u8 unknown30[0x8];
    Object05938c40_38
        *unknown38; /* +0x38: its +0x30 is set at +0x40 of an object by FUN_00c68570 */
    ScriptFunctions05938c40 *functions; /* +0x40 */
    Holder0139d9f0 *unknown48;          /* +0x48 */
    u8 unknown50[0x8];
    /* +0x58: the views, one picked by +0x88 while bit 0 of the owner's
     * flags is set (Object016a7650::currentView, FUN_01336680; how many not
     * traced) */
    View01336680 *views[6];
    u32 current; /* +0x88 */
    u8 unknown8c[0x24];
    CommandQueue05938c40 *queue; /* +0xb0 */
    Object016b7c28 *unknownb8;   /* +0xb8: tlg_game_object016b7c28.h */
    /* +0xc0: the holder the RagdollExt objects are added to by their
     * constructor (FUN_00d1da80) and taken out of by their destructor
     * (FUN_00d1dc40), null when there is none (`test rdi, rdi` at 0xd15790
     * and 0xd15801) */
    Object00d1da80 *holderc0;
    u8 unknownc8[0x8];
    Dispatcher00c644d0 *links; /* +0xd0 */
    /* +0xd8: the open script modules, from which FUN_00c1a0c0 takes a
     * behaviour's module (FUN_00cb58b0; tlg_game_module00cb57e0.h) */
    Pool00cb5ce0 *modules;
    u8 unknowne0[0x10];
    /* +0xf0: the emitters, each added by its constructor (FUN_00e871f0,
     * 0xe873a9: `mov r15, [rax+0xf0]`) */
    Emitters05938c40 *emitters; /* derived name */
    Table00ca41c0 *objects;     /* +0xf8: the counted objects by name (derived name) */
    /* +0x100: the lists of four classes of objects, each object added by
     * its constructor (tlg_game_list00d62e30.h) */
    List00d62e30 *unknown100;
    World05938c40 *world; /* +0x108 */
    u8 unknown110[0x4c];
    /* +0x15c and +0x160: a number and a name the unique names of objects
     * are made with (FUN_00cbabf0: "%d%s%d%p" of a number, the name's
     * string, the number and the object) */
    int unknown15c;
    Name unknown160;
    u8 unknown164[0x24];
    /* +0x188: the longest step of a frame, in seconds: the debug command
     * "minfps <n>" stores 1 / n here (FUN_00203850) */
    float longestStep; /* derived name */
    float
        unknown18c; /* +0x18c: a time, by its use (FUN_00822740 takes the sine of five times it) */
    u8 unknown190[0x4];
    /* +0x194: a frame's time, the "edt" key of the script's table "Engine"
     * (leaf_00c88150.cpp); timers add it (FUN_00b0ffe0), the script's
     * "Tick" (FUN_013a64a0) and its mission events (FUN_008ee400) take it
     * after the value at +0x19c */
    float edt;
    u8 unknown198[0x4];
    float
        unknown19c; /* +0x19c: a float (FUN_00a2a410 adds it, `vaddss xmm0, xmm0, [rdx+0x19c]`); FUN_007a9800 copies it whole into its two commands of kind 6, a load only stored that InstCombine makes an integer one */
    u8 unknown1a0[0x20];
    /* +0x1c0: 1 while the game is paused by the debug command "pause", 0
     * again from "resume" (FUN_00203850) */
    int paused; /* derived name */
    u8 unknown1c4[0xd6c];
    Commands05938c40 *commands; /* +0xf30: the game's commands by name (FUN_00c52070) */
    u8 unknownf38[0x20];
    Chunks05938c40 *chunks; /* +0xf58 */
    u8 unknownf60[0x8];
    /* +0xf68: the trophies, handed with a trophy's name to FUN_00cb5f90
     * (leaf_001b3410.cpp, leaf_00ad11a0.cpp: `mov rdi, [rax+0xf68]`) */
    Trophies00cb5f90 *trophies;
    Object05938c40_f70 *unknownf70; /* +0xf70 */
    /* +0xf78: the rigid-body snoopers: an RBSnoopExt adds itself to them
     * from its constructor (FUN_00cf1d70, 0xceffbd); the script's
     * RBSnooper_AllSuspend reads them (leaf_00cf2ab0.cpp) */
    Object016b9a08 *snoopers; /* derived name */
    int unknownf80;           /* +0xf80: set to 1 by FUN_00afcf70 */
};

static_assert(offsetof(Object05938c40, views) == 0x58 &&
                  offsetof(Object05938c40, current) == 0x88 &&
                  offsetof(Object05938c40, modules) == 0xd8 &&
                  offsetof(Object05938c40, objects) == 0xf8,
              "Object05938c40::modules");
static_assert(offsetof(Object05938c40, trophies) == 0xf68 &&
                  offsetof(Object05938c40, unknownf70) == 0xf70,
              "Object05938c40::trophies");

extern Object05938c40 *D_5938c40;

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

#endif
