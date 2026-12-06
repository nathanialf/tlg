/* src/include/tlg_game_object013d35e0.h: members of the classes over
 * Object00c1b7f0 whose destructors those classes call out of line (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013D35E0_H
#define TLG_GAME_OBJECT013D35E0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_block.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"

/* derived names: the member whose complete destructor is 0x13d35e0 (its row
 * named for it, D15): at +0x540 of the class whose destructor is 0x1216120
 * and at +0x690 of the one whose destructor is 0xf59820, the last member
 * of each (`lea rdi, [r14+0x540]; call 0x13d35e0`). Polymorphic; its
 * destructor is not written, and its fields are not traced. */
class Object013d35e0 /* derived name */
{
  public:
    virtual ~Object013d35e0();

  private:
    u8 unknown8[0x228];
};

/* derived names: an entry of the table below: a singly linked list from
 * each of its 0x80 buckets (`mov rbx, [rbx+0x18]` the next one); the
 * pointers at +0x0 and +0x10 are handed to FUN_002049f0 (`mov rdx, [rbx];
 * mov rcx, [rbx+0x10]; mov edi, 2; xor esi, esi`, 0x1478610). The rest is
 * not traced. */
struct Entry01343090 { /* derived name */
    void *unknown0;    /* +0x0 */
    u8 unknown8[0x8];
    void *unknown10;     /* +0x10 */
    Entry01343090 *next; /* +0x18 */
};

void FUN_002049f0(int kind, bool flag, void *first, void *second); /* derived name; not traced */

/* derived names: a block of the chain at +0x410 of the table below, the next
 * one at +0x1008 (as Chunk01350030) */
struct Chunk01343090 { /* derived name */
    u8 unknown0[0x1008];
    Chunk01343090 *next; /* +0x1008 */
};

/* derived names: the table at +0x108 of the object below: a lock word at
 * +0x0 and 0x80 buckets from +0x8 (FUN_01343090 tests the count at +0x408
 * and takes the lock with `lock cmpxchg [rdi], r15d`), and a chain of
 * blocks at +0x410. Its destructor empties it again and releases the
 * blocks first to last through FUN_00ebf3f0, the head stored after each,
 * as Object016cabc8's does (0x20438f, inlined in the pool's destructor:
 * the release's own null test kept, the release a call at the unit stage). */
class Table01343090 /* derived name */
{
  public:
    ~Table01343090()
    {
        FUN_01343090();
        while (chunks) {
            Chunk01343090 *next = chunks->next;
            FUN_00ebf3f0(chunks);
            chunks = next;
        }
    }

    void FUN_01343090(); /* derived name: not traced */

    int lock; /* +0x0 */
    u8 unknown4[0x4];
    Entry01343090 *buckets[0x80]; /* +0x8 */
    unsigned count;               /* +0x408 */
    u8 unknown40c[0x4];
    Chunk01343090 *chunks; /* +0x410 */
};

/* derived names: the class whose vtable is at 0x16b83f0
 * (config/vtables.derived.base.txt), derived from Object016ba190: its
 * complete destructor FUN_00c254e0 stores its vptr and tail-calls the
 * base's, its body empty (leaf_00c254e0.cpp); FUN_00c254f0, slot 1, is the
 * deleting one. 0x100 bytes (the base ends at +0xf8,
 * tlg_game_object016ba190.h): its creator FUN_00c25350 allocates 0x100 (`mov
 * edi, 0x100`) and writes +0xf8 = 0 and +0xfc = 1.0f (0xc2547e, 0xc25489);
 * the word at +0x100 is Object016a76f8's. */
class Object00c254e0 : public Object016ba190 /* derived name */
{
  public:
    virtual ~Object00c254e0();

    u8 unknownf8[0x8];
};

/* derived names: the class whose vtable is at 0x16a76f8
 * (config/vtables.derived.base.txt), a counted object holding that table at
 * +0x108, its own word at +0x100 after its bases' 0x100 bytes: a component of a node (its
 * creator FUN_00204080 allocates 0x540 bytes and builds the root with `call
 * 0xd23490`; slot 6 the root's 0x1343880). Its complete destructor
 * FUN_00204320 (leaf_00204320.cpp) runs the entries out and empties the
 * table, the table's own destructor empties it again and releases its
 * blocks, and Object00c254e0's destructor follows inline (`mov [r15],
 * 0x16b8400; jmp 0xd237d0`); FUN_00204430, slot 1, is the deleting one. */
class Object016a76f8 : public Object00c254e0 /* derived name */
{
  public:
    virtual ~Object016a76f8();

    /* derived name: the base's +0x48 made 16 less bit 1 of +0x100
     * (FUN_00f3dc10, FUN_00344450 and the pool holders' destructors,
     * 0x325f0f: `bextr ecx, [rax+0x100], 0x101; sub edx, ecx`) */
    void resetUnknown48()
    {
        unknown48 = 16 - ((unknown100 >> 1) & 1);
    }

    /* every entry of the table handed to FUN_002049f0, the table passed to
     * FUN_01343090, the object to FUN_00c5a160. Declared inline: its
     * holders' destructors inline it (cost 140, under the hinted 325) */
    inline void close() /* derived name */
    {
        for (int i = 0; i < 0x80; ++i)
            for (Entry01343090 *entry = table.buckets[i]; entry; entry = entry->next)
                FUN_002049f0(2, false, entry->unknown0, entry->unknown10);
        table.FUN_01343090();
        FUN_00c5a160(this);
    }

    unsigned unknown100; /* +0x100: set to 3 by the creators (0x204217 `mov
                          * dword [rbx+0x100], 3`) */
    u8 unknown104[0x4];
    Table01343090 table; /* +0x108 */
};

/* derived names: a counted reference to such an object, given up by
 * shutdown(): every entry of the table handed to FUN_002049f0, the table
 * passed to FUN_01343090, the object to FUN_00c5a160, then the reference
 * emptied, all behind a test of the reference (the destructors 0x14785c0
 * and 0x13d3970 begin with it; 0x1227c70 and 0xf96800 run it on a member's
 * at +0x8d0 while their object is active). A reference to one kind of pool:
 * each holder's is an instantiation of its own, with one caller, and the
 * base has it inlined at all four, and in 62 functions in all (68 sites:
 * no out-of-line copy of it is left). The test is shutdown()'s and the rest
 * close()'s, declared `inline`: one body costs 340 to the stage-1 inliner,
 * over the 325 a hinted function is allowed, while shutdown() alone costs
 * 20 and close() 320. close() is kept out of shutdown() (inlining it would
 * stop shutdown() being inlined into its caller, which costs less: the
 * inliner's deferral) and inlined into the holder after it, under 325. */
template <class P> class PoolRef01343090 /* derived name */
{
  public:
    void shutdown() /* derived name */
    {
        if (P *held = pool.get())
            close(held);
    }

    /* the same, the pool's word at +0x48 reset first: the reference read
     * again for the rest (0x325f1d: `mov r12, [r15]` after the store) */
    void resetAndShutdown() /* derived name */
    {
        if (pool.get()) {
            pool.get()->resetUnknown48();
            close(pool.get());
        }
    }

    /* the pool closed when there is one and the reference emptied either
     * way: the exchange reached from the test's null arm (0x22fe8f: `je
     * 0x22feec`, the compare-and-swap loop after the close) */
    void closeAndClear() /* derived name */
    {
        if (P *held = pool.get())
            held->close();
        pool.clear();
    }

    P *get() const
    {
        return pool.get();
    }

  private:
    inline void close(P *held) /* derived name */
    {
        held->close();
        pool.clear();
    }

    AtomicRef0045c470<P> pool;
};

/* derived names: the kinds of pool the members below refer to; nothing of
 * them is traced but their base. */
class Pool016d6a50 : public Object016a76f8 /* derived name */
{
};

class Pool016d39f0 : public Object016a76f8 /* derived name */
{
};

class Pool0147a620 : public Object016a76f8 /* derived name */
{
};

class Pool013dc6c0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the polymorphic members whose complete destructors are
 * 0x14785c0 (vtable 0x16d6a50, config/vtables.derived.base.txt; at +0x340
 * of the class whose destructor is 0x1216120) and 0x13d3970 (vtable
 * 0x16d39f0; at +0x390 of the one whose destructor is 0xf59820). Each
 * destructor gives up the pool its reference at +0x168 holds
 * (PoolRef01343090::shutdown()); each is defined in a file of its own
 * (leaf_014785c0.cpp, leaf_013d3970.cpp) and its holder calls it, as in the
 * base. FUN_01478d80 and FUN_013d4850, slot 1, are the deleting ones. The
 * rest is not traced. */
class Object016d6a50 /* derived name */
{
  public:
    virtual ~Object016d6a50();

  private:
    u8 unknown8[0x160];
    PoolRef01343090<Pool016d6a50> pool; /* +0x168 */
};

class Object016d39f0 /* derived name */
{
  public:
    virtual ~Object016d39f0();

  private:
    u8 unknown8[0x160];
    PoolRef01343090<Pool016d39f0> pool; /* +0x168 */
};

/* derived names: the polymorphic members whose complete destructors are
 * 0x147a620 (at +0x2d0 of the class whose destructor is 0x1227c70) and
 * 0x13dc6c0 (at +0x2f0 of the one whose destructor is 0xf96800), their rows
 * named for them (D15); the holder gives up the pool the reference at
 * +0x8d0 holds while it is active (inlined at 0x1227d41 and 0xf968d1). The
 * destructors are not written; the rest is not traced. */
class Object0147a620 /* derived name */
{
  public:
    virtual ~Object0147a620();

    u8 unknown8[0x8c8];
    PoolRef01343090<Pool0147a620> pool; /* +0x8d0 */
    u8 unknown8d8[0x18];
};

class Object013dc6c0 /* derived name */
{
  public:
    virtual ~Object013dc6c0();

    u8 unknown8[0x8c8];
    PoolRef01343090<Pool013dc6c0> pool; /* +0x8d0 */
    u8 unknown8d8[0x18];
};

struct Owned00f71430;

/* derived names: the object the references of the member below hold; the
 * one at +0xc8 points back at +0xa0, cleared when the member lets it go
 * (FUN_013d6920). The rest is not traced. */
class Value013d6ba0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x7c];
    void *unknowna0; /* +0xa0 */
};

/* derived names: the member whose complete destructor is 0x13d6ba0 (its row
 * named for it, D15; leaf_013d6ba0.cpp): two at +0x4b0 and +0x590 of the
 * class whose destructor is 0xf71430, which calls FUN_013d6920 on each while
 * it is active and destroys them last first (`lea rdi, [r14+0x590]; lea
 * rbx, [r14+0x4b0]; call 0x13d6ba0`). Not polymorphic. Counted references
 * at +0x88, +0x90 and +0xc8 (the destructor drops them, the last declared
 * first; FUN_013d6920 empties them by exchange) and an object owned at
 * +0xc0 (deleted by FUN_013d6920, not by the destructor); the rest is not
 * traced. */
class Object013d6ba0 /* derived name */
{
  public:
    ~Object013d6ba0();

    void FUN_013d6920(); /* derived name */

  private:
    u8 unknown0[0x88];
    AtomicRef0045c470<Value013d6ba0> unknown88; /* +0x88 */
    AtomicRef0045c470<Value013d6ba0> unknown90; /* +0x90 */
    u8 unknown98[0x28];
    Owned00f71430 *ownedc0;                     /* +0xc0 */
    AtomicRef0045c470<Value013d6ba0> unknownc8; /* +0xc8 */
    u8 unknownd0[0x10];
};

/* derived names: an object deleted while its holder is active, its
 * destructor inlined (0xf71553: the block at +0x60 released, then
 * FUN_0134f620 on +0x20 and FUN_01347230 on +0x8, then the storage): at
 * +0x680 of the class whose destructor is 0xf71430, at +0xaf20 of what the
 * pointer at +0x220 of the one whose destructor is 0x11e5830 leads to, at
 * +0x400 of Object01052d30. The rest is not traced. */
struct Owned00f71430 { /* derived name */
    u8 unknown0[0x8];
    Object01347230 array8;  /* +0x8 */
    Object0134f620 array20; /* +0x20 */
    u8 unknown38[0x28];
    OwnedBlock05943280 block60; /* +0x60 */
};

/* derived names: the object at +0x2a0 of the class whose destructor is
 * 0x1048190, deleted while that object is active (`call 0x1052d30; mov rdi,
 * rbx; call 0x14b0248`: the complete destructor, then the storage). Not
 * polymorphic. Its destructor is not written; it releases what it holds up
 * to +0x4c0. */
class Object01052d30 /* derived name */
{
  public:
    ~Object01052d30();

  private:
    u8 unknown0[0x4c8];
};

#endif
