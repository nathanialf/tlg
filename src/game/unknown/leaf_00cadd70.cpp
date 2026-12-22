/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_kindcollect.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8d40.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_shared.h"

/* derived names: the block lists of leaf_013ace60.cpp (not traced here)
 * and the object D_59455b8 points to, as far as the destructor below reads
 * it: two of them, at +0x100 and +0x108 */
struct Blocks013ace60;

void FUN_013ace60(Blocks013ace60 *list, int i); /* derived name */

struct Object059455b8 {
    /* derived names: a block given back to each list (the index read
     * before the list: `mov esi, [r14+0xf8]` before `mov rdi, [rbx+0x100]`) */
    void freeBlock100(int i)
    {
        FUN_013ace60(blocks100, i);
    }

    void freeBlock108(int i)
    {
        FUN_013ace60(blocks108, i);
    }

    u8 unknown0[0x100];
    Blocks013ace60 *blocks100; /* +0x100 */
    Blocks013ace60 *blocks108; /* +0x108 */
};

extern Object059455b8 *D_59455b8;

/* derived names: the object the class below owns at +0x100, deleted by its
 * destructor: four shared objects held at +0x60, +0x78, +0x90 and +0xa8;
 * the other fields are not traced */
struct Owned00cadd70 {
    u8 unknown0[0x60];
    SharedRef00901550<JsUnknown> shared60; /* +0x60 */
    u8 unknown68[0x10];
    SharedRef00901550<JsUnknown> shared78; /* +0x78 */
    u8 unknown80[0x10];
    SharedRef00901550<JsUnknown> shared90; /* +0x90 */
    u8 unknown98[0x10];
    SharedRef00901550<JsUnknown> sharedA8; /* +0xa8 */
};

/* derived names: elements of the array at +0x110 with nothing to release
 * (not traced) */
struct Element00cadd70 {
    u8 unknown0[0x4];
};

/* derived names: the class whose vtable is at 0x16b8ea0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00cabe60
 * and its destructor FUN_00cadd70), derived from Object016b8d40 (the class
 * whose destructor is 0xca38f0): the base's slots and fields are not
 * traced, so the bytes below the first member here are the base's or this
 * class's. Its own fields are traced where the destructor reads them or
 * tears them down: counted references from +0x80, the blocks it holds in
 * the two lists of D_59455b8 at +0xf8 and +0xfc (none when negative), the
 * owned object at +0x100, a reference at +0x108 and two arrays at +0x110
 * and +0x128. */
class Object016b8ea0 : public Object016b8d40 /* derived name */
{
  public:
    /* inlined in the creator FUN_00cabe60 (0xcabf68 to 0xcac03c): the
     * base's constructor (0xca34c0) out of line, then the registered
     * defaults (the four floats one 16-byte constant at +0x58), the centre
     * and the references from +0x70 cleared, no blocks yet (-1), the two
     * arrays (each reads the thread's heap for its owner's index), and the
     * 0x50 bytes at +0xa8 cleared last */
    Object016b8ea0(const Name &name)
        : Object016b8d40(name), simFlags(4), simFadeLength(25.0f), simFadeDemoLength(25.0f),
          simFadeSpeed(0.2f), simFadeValue(1.0f), simFadeCenter(0.0f, 0.0f, 0.0f, 0.0f),
          blockF8(-1), blockFC(-1), owned(0)
    {
        memset(unknownA8, 0, sizeof(unknownA8));
    }

    virtual ~Object016b8ea0();

    /* slot 7, FUN_00caf450: the meshes under the node gathered again */
    virtual void FUN_001af750();

  private:
    /* registered fields of "VertexCluster" (FUN_00cac080 at 0xcadbc3, 0x140
     * bytes, parent Modifier) */
    u32 simFlags;            /* +0x54 */
    float simFadeLength;     /* +0x58 */
    float simFadeDemoLength; /* +0x5c */
    float simFadeSpeed;      /* +0x60 */
    float simFadeValue;      /* +0x64 */
    Float4A simFadeCenter;   /* +0x70 */
    /* +0x80: handed to every component of the node's tree (FUN_00caf450) */
    Ref00503fb0<Object016b9108> held80;
    Ref00503fb0<Object016b9108> held88; /* +0x88: registered "StreamBuffer" */
    Ref00503fb0<Object016b9108> held90; /* +0x90: registered "StreamBuffer" */
    Ref00503fb0<Object016b9108> held98; /* +0x98: registered "StreamBuffer" */
    Ref00503fb0<Object016b9108> heldA0; /* +0xa0: registered "StreamBuffer" */
    u8 unknownA8[0x50];
    int blockF8;                             /* +0xf8: in D_59455b8's list at +0x100 */
    int blockFC;                             /* +0xfc: in D_59455b8's list at +0x108 */
    Owned00cadd70 *owned;                    /* +0x100 */
    Ref00503fb0<Object016b9108> held108;     /* +0x108: registered "VertexClusterParam" */
    Array01343a80<Element00cadd70> centers;  /* +0x110 */
    RefArray0134f620<Object016d16a0> meshes; /* +0x128: registered "Mesh" */
};

static_assert(sizeof(Object016b8ea0) == 0x140, "Object016b8ea0");

/* derived name: the complete destructor FUN_00cadd70: the owned object
 * deleted and its pointer cleared when there is one (the null arm skips
 * the store: `je` past it), the two blocks freed in D_59455b8's lists when there is one,
 * then both set to none; the members are released, last first, and the
 * base's destructor 0xca38f0 runs as a tail call. FUN_00cae220, slot 1, is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016b8ea0::~Object016b8ea0()
{
    if (owned) {
        delete owned;
        owned = 0;
    }
    if (Object059455b8 *blocks = D_59455b8) {
        blocks->freeBlock100(blockF8);
        blocks->freeBlock108(blockFC);
    }
    blockF8 = -1;
    blockFC = -1;
}

/* derived name: slot 7 (0xcaf450): the object at +0x80, when there is one,
 * set in every component of the node's tree, then the tree's meshes gathered
 * into the array afresh, under its lock */
void Object016b8ea0::FUN_001af750()
{
    if (held80.get())
        FUN_01370670(node, FUN_00ca4360, held80.get());
    meshes.lock.lock();
    meshes.setSize(0);
    FUN_013ad030(node, &meshes);
    meshes.lock.unlock();
}

/* derived name: the type of Object016b8ea0 ("VertexCluster") */
extern Type00503fb0 *D_59455a0;

/* derived name: the creator of Object016b8ea0, of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x140 bytes are
 * allocated, the creation lock taken, the type left for Object016b9108's
 * constructor (`mov [0x59458a8], rax` at 0xcabf61) and the object
 * constructed in place */
Object016b9108 *FUN_00cabe60(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8ea0));
    D_59458a4.lock();
    D_59458a8 = D_59455a0;
    return new (memory) Object016b8ea0(name);
}
