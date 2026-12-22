/* src/include/tlg_game_object013d35e0.h: members of the classes over
 * Object00c1b7f0 whose destructors those classes call out of line (game
 * region; docs/TARGETS.md). Every name here is derived. The member whose
 * destructor is 0x13d35e0 is Object016d3b48 (tlg_game_object016d3b98.h). */
#ifndef TLG_GAME_OBJECT013D35E0_H
#define TLG_GAME_OBJECT013D35E0_H

#include "tlg_types.h"
#include "tlg_simd.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_block.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object016d3b98.h"
#include "tlg_game_table01343090.h"

void FUN_002049f0(int kind, bool flag, void *first, void *second); /* derived name; not traced */

/* derived name: the class of DebugMesh's "id", whose destructor is defined
 * in another unit (member00c254e0.cpp) with an empty body. The base shows
 * the call at both sites that destroy a DebugMesh, 0xc254e0 and 0x204407
 * (DebugGeometry's destructor): in the unit's own compile the member's
 * destructor body is not visible, so clang keeps DebugMesh's vptr store
 * (CGClass.cpp 3.7.1 lines 1356-1368, CanSkipVTablePointerInitialization,
 * FieldHasTrivialDestructorBody), and the link inlines the empty call, as
 * for Member01499f30 (tlg_game_object01499f30.h). */
struct DebugMeshId00c254e0 { /* derived name */
    ~DebugMeshId00c254e0();

    unsigned value; /* derived name */
};

/* derived names: the class whose vtable is at 0x16b83f0
 * (config/vtables.derived.base.txt), derived from Object016ba190, the
 * registered "DebugMesh" (the type at 0x59385b8: 0x100 bytes, parent
 * "RenderExt", its field "id" at +0xf8): its complete destructor
 * FUN_00c254e0 stores its vptr and tail-calls the base's, its body empty
 * and the id's destructor in another file (DebugMeshId00c254e0)
 * (leaf_00c254e0.cpp); FUN_00c254f0, slot 1, is the deleting one. 0x100
 * bytes (the base's data end at +0xf8, tlg_game_object016ba190.h): its
 * creator FUN_00c25350 allocates 0x100 (`mov edi, 0x100`) and writes +0xf8
 * = 0 and +0xfc = 1.0f (0xc2547e, 0xc25489); the word at +0x100 is
 * Object016a76f8's. */
class Object00c254e0 : public Object016ba190 /* derived name */
{
  public:
    /* built in line by its creator FUN_00c25350 after Object016ba190's
     * constructor (`call 0xd23490`), in the order the stores are made
     * (0xc2546e to 0xc254a1) */
    Object00c254e0(const Name &name) : Object016ba190(name)
    {
        layer = 16;
        unknown34 = 2;
        id.value = 0;
        unknownfc = 1.0f;
        flags16 |= 1;
        category = 1;
        renderableFlags = 1;
    }

    virtual ~Object00c254e0();

    DebugMeshId00c254e0 id; /* +0xf8: zero from the creator */
    float unknownfc;        /* +0xfc: 1.0f from the creator */
};

static_assert(sizeof(Object00c254e0) == 0x100 && __builtin_offsetof(Object00c254e0, id) == 0xf8,
              "Object00c254e0: the registered DebugMesh");

/* derived name: raised by each Object016a76f8 made (`inc dword [0x57c9b10]`
 * at 0x204211 and 0x760b71), 0x1192 from FUN_001bd010 (0x1bda23); nothing
 * else reads it */
extern int D_57c9b10;

/* derived names: the class whose vtable is at 0x16a76f8
 * (config/vtables.derived.base.txt), the registered "DebugGeometry" (the
 * type at 0x57c9b08: 0x540 bytes, parent "DebugMesh", its field "flags" at
 * +0x100), the object FUN_002054d0 makes from that type: a counted object
 * holding that table at +0x108, its flags at +0x100 after its bases' 0x100
 * bytes: a component of a node (its creator FUN_00204080 allocates 0x540
 * bytes and builds the root with `call 0xd23490`; slot 6 the root's
 * 0x1343880). Its complete destructor
 * FUN_00204320 (leaf_00204320.cpp) runs the entries out and empties the
 * table, the table's own destructor empties it again and releases its
 * blocks, and Object00c254e0's destructor follows inline (`mov [r15],
 * 0x16b8400; jmp 0xd237d0`); FUN_00204430, slot 1, is the deleting one. */
class Object016a76f8 : public Object00c254e0 /* derived name */
{
  public:
    /* built in line by its creators FUN_00204080 and FUN_007609e0: the
     * table emptied (+0x108 to +0x520), the count of the objects made
     * raised, the flags 3 (0x2041dc to 0x204217) */
    Object016a76f8(const Name &name) : Object00c254e0(name)
    {
        ++D_57c9b10;
        flags = 3;
    }

    virtual ~Object016a76f8();

    /* slots 7 and 8: put on the list of them all once, and taken off it
     * (leaf_00204450.cpp) */
    virtual void FUN_001af750(); /* FUN_00204450 */
    virtual void slot8();        /* derived name; FUN_002046d0 */

    /* derived name: the layer made 16 less bit 1 of the flags
     * (FUN_00f3dc10, FUN_00344450 and the pool holders' destructors,
     * 0x325f0f: `bextr ecx, [rax+0x100], 0x101; sub edx, ecx`) */
    void resetLayer()
    {
        layer = 16 - ((flags >> 1) & 1);
    }

    /* every entry of the table handed to FUN_002049f0, the table passed to
     * FUN_01343090, the object to FUN_00c5a160. Declared inline: its
     * holders' destructors inline it (cost 140, under the hinted 325) */
    inline void close() /* derived name */
    {
        for (int i = 0; i < 0x80; ++i)
            for (Entry01343090 *entry = table.buckets[i]; entry; entry = entry->next)
                FUN_002049f0(2, false, entry->key, entry->unknown10);
        table.FUN_01343090();
        FUN_00c5a160(this);
    }

    unsigned flags; /* +0x100: set to 3 by the creators (0x204217 `mov
                     * dword [rbx+0x100], 3`) */
    u8 unknown104[0x4];
    Table01343090 table; /* +0x108 */
    /* +0x528: to the registered size, the creator's allocation (0x540) */
    u8 unknown528[0x18];
};

static_assert(sizeof(Object016a76f8) == 0x540 && __builtin_offsetof(Object016a76f8, flags) == 0x100,
              "Object016a76f8: the registered DebugGeometry");

/* ProxyDebugMesh (registered: size 0x540, parent DebugGeometry =
 * Object016a76f8), its vtable at 0x16ac868 (stored by its creator
 * FUN_007609e0 at 0x760b77); its complete destructor
 * FUN_00760bc0 (leaf_00760bc0.cpp) has its own body empty, so the base
 * destructor runs as a tail call; slot 1 (0x760bd0) the deleting destructor
 * calling 0x204320 before operator delete. Built in line by the creator:
 * Object016a76f8's constructor, then bit 4 of the flags at +0x38
 * (`or byte [rbx+0x38], 0x10` at 0x760b8b) */
class ProxyDebugMesh : public Object016a76f8
{
  public:
    ProxyDebugMesh(const Name &name) : Object016a76f8(name)
    {
        renderableFlags |= 0x10;
    }

    virtual ~ProxyDebugMesh();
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
            pool.get()->resetLayer();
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

    /* the reference emptied by compare-and-swap, the pool left open
     * (Entry00a925e0's constructor: 0xa91e84, no close) */
    void clear() /* derived name */
    {
        pool.clear();
    }

    P *get() const
    {
        return pool.get();
    }

    /* a pool made for `parent` by FUN_002054d0 with `flag` and exchanged in
     * (Object016c7948's slot 11 for its nodes and edges: 0x822ffe, 0x82307b);
     * whether one was made handed back (Object016ae088's constructor tests
     * it: 0x7eb4b4) */
    int make(Object016b9108 *parent, int flag) /* derived name */
    {
        return FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&pool), parent,
                            flag);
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
/* derived names: the class of the vtable at 0x16d6a70
 * (config/vtables.derived.base.txt, stored by FUN_01215b10 alone): two
 * members of the class below, at its +0x50 and +0x90: 0x30 bytes from
 * +0x10 cleared by the constructor and again by the holder's (two
 * overlapping 32-byte stores each time: 0x1215e2d, 0x1215fe2). Its
 * virtual functions are not traced. */
class Object016d6a70 /* derived name */
{
  public:
    Object016d6a70() : unknown10() {}

    virtual void slot0(); /* not traced */

    void clear() /* derived name */
    {
        memset(unknown10, 0, sizeof(unknown10));
    }

  private:
    Vec4 unknown10[3]; /* +0x10 */
};

class Object016d6a50 /* derived name */
{
  public:
    /* defined with its holder (tlg_game_object016c2098.h): it reads the
     * including unit's VECTOR_W */
    inline Object016d6a50();

    virtual ~Object016d6a50();

  private:
    void *unknown8;                     /* +0x8: null from the constructor; not traced */
    void *unknown10;                    /* +0x10: null from the constructor; not traced */
    int unknown18;                      /* +0x18: zero from the constructor; not traced */
    float unknown1c;                    /* +0x1c: 1.0f from the constructor; not traced */
    int unknown20;                      /* +0x20: zero from the constructor; not traced */
    void *unknown28;                    /* +0x28: null from the constructor; not traced */
    void *unknown30;                    /* +0x30: null from the constructor; not traced */
    float unknown38;                    /* +0x38: 30.0f from the constructor; not traced */
    float unknown3c;                    /* +0x3c: 30.0f from the constructor; not traced */
    int unknown40;                      /* +0x40: zero from the constructor; not traced */
    Object016d6a70 part50;              /* +0x50 */
    Object016d6a70 part90;              /* +0x90 */
    Vec4 unknownd0;                     /* +0xd0: zero from the constructor; not traced */
    Vec4 unknowne0;                     /* +0xe0: VECTOR_W from the constructor; not traced */
    Vec4 unknownf0;                     /* +0xf0: zero from the constructor; not traced */
    Vec4 unknown100;                    /* +0x100: VECTOR_W from the constructor; not traced */
    u8 unknown110[0x40];                /* +0x110: zero from the constructor; not traced */
    void *unknown150;                   /* +0x150: null from the constructor; not traced */
    float unknown158;                   /* +0x158: 0.8f from the constructor; not traced */
    float unknown15c;                   /* +0x15c: 10.0f from the constructor; not traced */
    int unknown160;                     /* +0x160: zero from the constructor; not traced */
    PoolRef01343090<Pool016d6a50> pool; /* +0x168 */
    Float4 unknown170; /* +0x170: VECTOR_W's lanes from the constructor; not traced */
    Float4 unknown180; /* +0x180: VECTOR_W's lanes from the constructor; not traced */
    Float4 unknown190; /* +0x190: zeros from the constructor; not traced */
    float unknown1a0;  /* +0x1a0: 1.0f from the constructor; not traced */
    Vec4 unknown1b0;   /* +0x1b0: VECTOR_W's lanes from the constructor; not traced */
    Vec4 unknown1c0;   /* +0x1c0: VECTOR_W's lanes from the constructor; not traced */
    float unknown1d0;  /* +0x1d0: zero from the constructor; not traced */
    float unknown1d4;  /* +0x1d4 */
    float unknown1d8;  /* +0x1d8 */
    float unknown1dc;  /* +0x1dc */
    float unknown1e0;  /* +0x1e0: 1.0f from the constructor; not traced */
    u8 unknown1e4[0x10];
    int unknown1f4; /* +0x1f4: zero from the constructor; not traced */
};

/* derived names: the class of the vtable at 0x16d3a10
 * (config/vtables.derived.base.txt, stored by FUN_00f58fd0 alone): two
 * members of the class below, at its +0x50 and +0x90, the shape of
 * Object016d6a70: 0x30 bytes from +0x10 cleared by the constructor and
 * again by the holder's (0xf59375, 0xf59509). Its virtual functions are
 * not traced. */
class Object016d3a10 /* derived name */
{
  public:
    Object016d3a10() : unknown10() {}

    virtual void slot0(); /* not traced */

    void clear() /* derived name */
    {
        memset(unknown10, 0, sizeof(unknown10));
    }

  private:
    Vec4 unknown10[3]; /* +0x10 */
};

/* the sibling of Object016d6a50: the same members at the same offsets
 * (FUN_00f58fd0 stores them as FUN_01215b10 stores the other's, 0xf592de to
 * 0xf59521; the two destructors are 0x1a9 bytes each), its own pool and
 * parts, and members of its own after them (0x260 bytes: the holder's next
 * store is at +0x5f0, 0x260 past the part's +0x390) */
class Object016d39f0 /* derived name */
{
  public:
    /* defined with its holder's constructor (func_00f6d1a0.cpp): it reads
     * the including unit's VECTOR_W */
    inline Object016d39f0();

    virtual ~Object016d39f0();

  private:
    void *unknown8;                     /* +0x8: null from the constructor; not traced */
    void *unknown10;                    /* +0x10: null from the constructor; not traced */
    int unknown18;                      /* +0x18: zero from the constructor; not traced */
    float unknown1c;                    /* +0x1c: 1.0f from the constructor; not traced */
    int unknown20;                      /* +0x20: zero from the constructor; not traced */
    void *unknown28;                    /* +0x28: null from the constructor; not traced */
    void *unknown30;                    /* +0x30: null from the constructor; not traced */
    float unknown38;                    /* +0x38: 30.0f from the constructor; not traced */
    float unknown3c;                    /* +0x3c: 30.0f from the constructor; not traced */
    int unknown40;                      /* +0x40: zero from the constructor; not traced */
    Object016d3a10 part50;              /* +0x50 */
    Object016d3a10 part90;              /* +0x90 */
    Vec4 unknownd0;                     /* +0xd0: zero from the constructor; not traced */
    Vec4 unknowne0;                     /* +0xe0: VECTOR_W from the constructor; not traced */
    Vec4 unknownf0;                     /* +0xf0: zero from the constructor; not traced */
    Vec4 unknown100;                    /* +0x100: VECTOR_W from the constructor; not traced */
    u8 unknown110[0x40];                /* +0x110: zero from the constructor; not traced */
    void *unknown150;                   /* +0x150: null from the constructor; not traced */
    float unknown158;                   /* +0x158: 0.8f from the constructor; not traced */
    float unknown15c;                   /* +0x15c: 10.0f from the constructor; not traced */
    int unknown160;                     /* +0x160: zero from the constructor; not traced */
    PoolRef01343090<Pool016d39f0> pool; /* +0x168 */
    Float4 unknown170; /* +0x170: VECTOR_W's lanes from the constructor; not traced */
    Float4 unknown180; /* +0x180: VECTOR_W's lanes from the constructor; not traced */
    Float4 unknown190; /* +0x190: zeros from the constructor; not traced */
    float unknown1a0;  /* +0x1a0: 1.0f from the constructor; not traced */
    Vec4 unknown1b0;   /* +0x1b0: VECTOR_W's lanes from the constructor; not traced */
    Vec4 unknown1c0;   /* +0x1c0: VECTOR_W's lanes from the constructor; not traced */
    float unknown1d0;  /* +0x1d0: zero from the constructor; not traced */
    float unknown1d4;  /* +0x1d4 */
    float unknown1d8;  /* +0x1d8 */
    float unknown1dc;  /* +0x1dc */
    float unknown1e0;  /* +0x1e0: 1.0f from the constructor; not traced */
    u8 unknown1e4[0x10];
    int unknown1f4; /* +0x1f4: zero from the constructor; not traced */
    /* +0x200 to +0x260: what this class has beyond Object016d6a50's
     * members, set at the end of its constructor's body, after the parts
     * are cleared again (0xf59529 to 0xf59575) */
    u8 unknown1f8[0x18];
    int unknown210; /* +0x210: 4 from the constructor; not traced */
    u8 unknown214[0xc];
    Vec4 unknown220;   /* +0x220: VECTOR_W's lanes from the constructor; not traced */
    Float4 unknown230; /* +0x230: (-45, 45, 0, 1) from the constructor; not traced */
    Float4 unknown240; /* +0x240: (-45, 45, 0, 1) from the constructor; not traced */
    float unknown250;  /* +0x250: 45.0f from the constructor; not traced */
    u8 unknown254[0xc];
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
    /* defined with its holder (tlg_game_object016bfba8.h): it reads the
     * including unit's VECTOR_W */
    inline Object013d6ba0();

    ~Object013d6ba0();

    void FUN_013d6920(); /* derived name */

  private:
    u8 unknown0[0x70]; /* +0x0: zero from the constructor; not traced */
    Vec4 unknown70;    /* +0x70: VECTOR_W from the constructor; not traced */
    int unknown80;     /* +0x80: zero from the constructor; not traced */
    int unknown84;     /* +0x84: -1 from the constructor; not traced */
    AtomicRef0045c470<Value013d6ba0> unknown88; /* +0x88 */
    AtomicRef0045c470<Value013d6ba0> unknown90; /* +0x90 */
    u8 unknown98[0x28];                         /* +0x98: zero from the constructor; not traced */
    Owned00f71430 *ownedc0;                     /* +0xc0 */
    AtomicRef0045c470<Value013d6ba0> unknownc8; /* +0xc8 */
    void *unknownd0;                            /* +0xd0: null from the constructor; not traced */
    u8 unknownd8[0x8];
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

#endif
