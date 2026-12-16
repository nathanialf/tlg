/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_libc.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cc398.h"
#include "tlg_game_shared.h"

/* derived names: the object the class below owns at +0xb0, deleted by its
 * destructor: four shared objects held at +0x60, +0x78, +0x90 and +0xa8;
 * the other fields are not traced */
struct OwnedB0016b8f60 {
    u8 unknown0[0x60];
    SharedRef00901550<JsUnknown> shared60; /* +0x60 */
    u8 unknown68[0x10];
    SharedRef00901550<JsUnknown> shared78; /* +0x78 */
    u8 unknown80[0x10];
    SharedRef00901550<JsUnknown> shared90; /* +0x90 */
    u8 unknown98[0x10];
    SharedRef00901550<JsUnknown> sharedA8; /* +0xa8 */
};

/* derived names: a list of blocks the class below owns at +0x100 and
 * +0x108 (the lists FUN_013ace60 works on, leaf_013ace60.cpp: its entries
 * at +0x0), deleted by its destructor; its entries' storage is an array of
 * its own */
struct BlockList016b8f60 {
    ~BlockList016b8f60()
    {
        delete[] blocks;
    }

    u8 *blocks; /* +0x0 */
    int count;  /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16b8f60
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00caf730
 * and its destructor FUN_00cafd10), derived from Object016cc398: the
 * object D_59455b8 points to (leaf_00cadd70.cpp reads its lists at +0x100
 * and +0x108). Its own fields are traced where the destructor tears them
 * down: counted references from +0x78 to +0xa0, the object it owns at
 * +0xb0, the two lists and an array at +0x110 (the locked array: its
 * lock word freed by the constructor, `mov dword [r12+0x124], 0`). */
class Object016b8f60;

/* derived name: the one object of the class (leaf_00cadd70.cpp), set by
 * the constructor */
extern Object016b8f60 *D_59455b8;

class Object016b8f60 : public Object016cc398 /* derived name */
{
  public:
    /* inlined in the creator FUN_00caf730 (0xcaf83d to 0xcaf8d7): the
     * base's constructor (0xca3bd0) out of line, the references, the int
     * at +0xa8, the owned object, the lists and the array; then the object
     * made the one (D_59455b8) and the 64 bytes at +0xc0 cleared */
    Object016b8f60(const Name &name)
        : Object016cc398(name), unknownA8(0), ownedB0(0), blocks100(0), blocks108(0)
    {
        D_59455b8 = this;
        memset(unknownC0, 0, sizeof(unknownC0));
    }

    virtual ~Object016b8f60();

  private:
    Ref00503fb0<Object016b9108> held78; /* +0x78 */
    Ref00503fb0<Object016b9108> held80; /* +0x80 */
    Ref00503fb0<Object016b9108> held88; /* +0x88 */
    Ref00503fb0<Object016b9108> held90; /* +0x90 */
    Ref00503fb0<Object016b9108> held98; /* +0x98 */
    Ref00503fb0<Object016b9108> heldA0; /* +0xa0 */
    int unknownA8;                      /* +0xa8: zero from the constructor */
    u8 unknownAc[0x4];
    OwnedB0016b8f60 *ownedB0; /* +0xb0 */
    u8 unknownB8[0x8];
    u8 unknownC0[0x40];           /* +0xc0: zero from the constructor's body */
    BlockList016b8f60 *blocks100; /* +0x100 */
    BlockList016b8f60 *blocks108; /* +0x108 */
    Array01343a80<u32> array110;  /* +0x110: elements not traced */
    u8 unknown128[0x18];          /* not stored by the constructor */
};

/* derived name: the complete destructor: the owned object is deleted, the
 * pointer to this object cleared, the two lists deleted, then the members
 * are torn down, last first, then the base's destructor inline.
 * FUN_00cb0270, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016b8f60::~Object016b8f60()
{
    delete ownedB0;
    D_59455b8 = 0;
    delete blocks100;
    delete blocks108;
}

static_assert(sizeof(Object016b8f60) == 0x140, "Object016b8f60");

/* derived name: the type of Object016b8f60 ("VertexClusterGroup",
 * FUN_00caf910 at 0xcafbd2: 0x140 bytes, parent ModifierGroup) */
extern Type00503fb0 *D_59455b0;

/* derived name: the creator of Object016b8f60, of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x140 bytes are
 * allocated, the creation lock taken, the type left for Object016b9108's
 * constructor (`mov [0x59458a8], rax` at 0xcaf836) and the object
 * constructed in place */
// NONMATCHING: 53/103 in a mini with leaf_0139e0d0.cpp and leaf_00cb65f0.cpp (round 1888C, 1
// compile): the zero int at +0xa8 joins the six references' run here (one memset of 0x34 bytes);
// the base clears the references as one 48-byte run (two overlapping ymm stores, +0x78 and +0x88)
// and stores the int (0xcaf869) and the owned pointer (0xcaf875) apart, and keeps the object in a
// second register with +0xc0 added for the body's clear (`mov r12, r14; add r14, 0xc0`). Not an
// array of six (round 1890C, 1 compile): the destructor's row FUN_00cafd10 releases +0xa0 down to
// +0x78 unrolled in the base, an array's destroy loop did not (7/338), and the creator stayed
// 53/103 with the int still merged; the six are separate members
Object016b9108 *FUN_00caf730(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8f60));
    D_59458a4.lock();
    D_59458a8 = D_59455b0;
    return new (memory) Object016b8f60(name);
}
