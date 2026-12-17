/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object0092cba0.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived name: the reference the pointer at 0x5821088 is (func_009518b0.cpp):
 * the particles' heap, "particleAllocator", made by FUN_00949e10 */
extern AtomicRef0045c470<Owner05943280> D_5821088;

/* derived names: the names the links of the object at +0x88 are made under
 * (func_009518b0.cpp builds them from strings) */
extern Name D_5821040;
extern Name D_5821044;
extern Name D_5821048;
extern Name D_582104c;
extern Name D_5821050;
extern Name D_5821054;
extern Name D_5821058;
extern Name D_582105c;
extern Name D_5821060;
extern Name D_5821064;
extern Name D_5821068;
extern Name D_582106c;
extern Name D_5821078;
extern Name D_582107c;

/* derived names: the two script C functions FUN_00949e10 registers, "PutParticlePM"
 * (0x646 bytes, not written) and "SetParticleDtMultiple" (leaf_00948bf0.cpp) */
int FUN_009485a0(lua_State *state);
int FUN_00948bf0(lua_State *state);

/* derived names: an entry of the table of 1024 buckets at +0x90: the hash,
 * a key, an array the entry owns (deleted with it: its block given back,
 * then operator delete, 0x949b54 to 0x949bab), the next entry; no name is
 * released with it */
struct Entry016b0f48 { /* derived name */

    ~Entry016b0f48()
    {
        delete values;
    }

    u32 hash;                   /* +0x0 */
    u32 key;                    /* +0x4 */
    Array01343a80<u32> *values; /* +0x8 */
    Entry016b0f48 *next;        /* +0x10 */
};

/* derived names: a slot of the ring at +0x21c0, 0x10 bytes: a reference and
 * a word not traced */
struct Slot016b0f48 {                         /* derived name */
    AtomicRef0045c470<Object016b9108> object; /* +0x0 */
    u8 unknown8[0x8];
};

/* derived names: a ring of 2048 references under a lock, read at +0x8000
 * and written at +0x8004 (the slot by the low 11 bits) */
struct Ring016b0f48 { /* derived name */

    /* empty: the slots' references cleared one by one, the counts and the
     * lock, then the slots cleared whole (0x948e5e to 0x948ead) */
    Ring016b0f48() : read(0), write(0)
    {
        memset(slots, 0, sizeof(slots));
    }

    /* every slot's reference released, first to last (0x9498c0 to
     * 0x949966), then the slots' own destructors, last first */
    ~Ring016b0f48()
    {
        for (int i = 0; i < 0x800; ++i)
            slots[i].object.release();
    }

    /* under the lock, the references between the read and the write
     * released in turn, then both cleared (0x94971e to 0x949813) */
    void clear()
    {
        lock.lock();
        while (read != write)
            slots[read++ & 0x7ff].object.release();
        read = 0;
        write = 0;
        lock.unlock();
    }

    Slot016b0f48 slots[0x800]; /* +0x0 */
    u32 read;                  /* +0x8000 */
    u32 write;                 /* +0x8004 */
    Lock059458a4 lock;         /* +0x8008 */
};

/* derived names: the class whose vtable is at 0x16b0f48
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00948c30
 * and its complete destructor FUN_00948ee0), a counted object (the count
 * at +0x8 cleared by the constructor after the vptr). The members are typed
 * from the destructor and the constructor's stores (the arrays' owners at
 * +0x10 of each, the table's 0x400 buckets of 0x18 bytes at +0x20a0); the
 * untraced runs have no destructor. The complete destructor is the class's
 * key function, so this file emits the vtable; FUN_00949df0, slot 1, is
 * the deleting one. */
class Object016b0f48 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b0f48();
    virtual ~Object016b0f48();
    int initialize(); /* derived name */

  private:
    u8 unknownc[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> references10;    /* +0x10 */
    RefArray0134f620<Object0092cba0> nodes28;                   /* +0x28: the scene nodes */
    Array01343a80<AtomicRef0045c470<Object016b9108>> objects40; /* +0x40 */
    Array01343a80<Ref00503fb0<Object016b9108>> references58;    /* +0x58 */
    Array01343a80<Ref00503fb0<Object016b9108>> references70;    /* +0x70 */
    AtomicRef0045c470<Object016bdb18> linked88;                 /* +0x88: holds links */
    NameTable<Entry016b0f48, 1024> entries90;                   /* +0x90 */
    u8 unknown20b0[0x80];
    Float4A unknown2130; /* +0x2130: (0, 0, 0, 1) from the constructor's body */
    u8 unknown2140[0x14];
    int unknown2154; /* +0x2154: 1 from the constructor */
    int unknown2158; /* +0x2158: 0 from the constructor */
    u8 unknown215c[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> references2160;    /* +0x2160 */
    Array01343a80<Ref00503fb0<Object016b9108>> references2178;    /* +0x2178 */
    Array01343a80<AtomicRef0045c470<Object016b9108>> objects2190; /* +0x2190 */
    /* +0x21a8 to +0x21bc: zero from the constructor; not traced */
    void *unknown21a8;
    int unknown21b0;
    int unknown21b4;
    int unknown21b8;
    u8 unknown21bc[0x4];
    Ring016b0f48 ring; /* +0x21c0, 0x8010 bytes */
    int unknowna1d0;   /* +0xa1d0: 0 from the constructor */
    int unknowna1d4;   /* +0xa1d4: 0 from the constructor */
};

/* FUN_00948c30: the members in order, the table's buckets and the held
 * reference cleared with one memset (0x948d61), then the vector set. */
Object016b0f48::Object016b0f48()
    : unknown2154(1), unknown2158(0), unknown21a8(0), unknown21b0(0), unknown21b4(0),
      unknown21b8(0), unknowna1d0(0), unknowna1d4(0)
{
    unknown2130.set(0.0f, 0.0f, 0.0f, 1.0f);
}

/* _ZN14Object016b0f48D1Ev (row FUN_00948ee0): the two particle globals
 * cleared in the script registry, the held object's links taken out of the
 * list at 0x59396d0 (as Object016acbe8::slot15, leaf_0076cd70.cpp) and the
 * reference emptied, the arrays emptied, the ring drained, the reference
 * at 0x5821088 emptied; then the members' destructors, last first. */
// NONMATCHING: written once from the base's order, its residual not worked: single-unit 3455 bytes against 3843 (the
// blocks of the arrays of elements with no destructor go back through FUN_00ebf3f0 there); not compared
Object016b0f48::~Object016b0f48()
{
    FUN_00c89a10(D_5938c40->functions, "PutParticlePM");
    FUN_00c89a10(D_5938c40->functions, "SetParticleDtMultiple");
    if (const Object016bdb18 *linked = linked88.get()) {
        if (linked->links.size() != 0) {
            Dispatcher00c644d0 *links = D_59396d0;
            for (int i = linked->links.size() - 1; i >= 0; --i) {
                const Link00c63970 &link = linked88.get()->links.at(i);
                for (unsigned n = link.count; n != 0; --n)
                    FUN_00c63970(links, link.first, link.second, linked88);
            }
        }
        linked88.clear();
    }
    references70.removeAll();
    references58.removeAll();
    references10.removeAll();
    nodes28.removeAll();
    objects40.removeAll();
    references2178.removeAll();
    references2160.removeAll();
    objects2190.removeAll();
    ring.clear();
    D_5821088.clear();
}

/* FUN_00949e10 (called by FUN_001bd010 on the object it made): the object
 * that holds the links made for 1024 and linked under the fourteen names,
 * each with an empty second name made for the call (14 slots, -0x38 to
 * -0xa0, each set to 0 before its call; nothing released after), the array of scene nodes set to 2048
 * empty references, +0x2154 set, the particles' heap of 64 MiB made over a
 * block of the first heap and named "particleAllocator", then the two
 * script functions registered; true */
int Object016b0f48::initialize()
{
    linked88.set(FUN_00c63220(0x400));
    FUN_00c633b0(D_59396d0, D_5821040, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821044, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821048, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582104c, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821050, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821054, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821058, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582105c, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821060, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821064, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821068, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582106c, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821078, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582107c, Name(), linked88);
    nodes28.setSize(0x800);
    unknown2154 = 1;
    void *block = D_5943280[0]->slot4(0x4000000, 0x20, 1);
    Object016b8bb0 *heap = new Object016b8bb0("particleAllocator");
    FUN_00c9e680(heap, block, 0x4000000);
    D_5821088.set(heap);
    ScriptFunctions05938c40 *functions = D_5938c40->functions;
    FUN_00c87e30(functions, "PutParticlePM", FUN_009485a0, 0);
    FUN_00c87e30(functions, "SetParticleDtMultiple", FUN_00948bf0, 0);
    return 1;
}
