/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_decal.h"

/* DecalPulseRedhot (registered: 0xb0 bytes, parent Decal = Decal,
 * its fields "level" +0x98 and "alpha" +0x9c, FUN_007da900 at 0x7dae77): its
 * vtable at 0x16adfe8 (stored by its creator FUN_007d8f60 at 0x7d90d6 and its
 * destructor). Built in line by the creator: Decal's constructor, the vptr,
 * 3 at +0x94, level cleared and the block at +0xa8 empty (0x7d90d9 to
 * 0x7d90ed); alpha and +0xa0 are not set there. A counted reference held in
 * a block of its own at +0xa8; the rest is not traced. */
class DecalPulseRedhot : public Decal
{
  public:
    DecalPulseRedhot(const Name &name) : Decal(name), unknown94(3), level(0.0f), heldA8(0) {}

    virtual ~DecalPulseRedhot();

  private:
    int unknown94; /* +0x94: 3 from the constructor; not traced */
    float level;   /* +0x98: "level" (registered) */
    float alpha;   /* +0x9c: "alpha" (registered) */
    u8 unknownA0[0x8];
    Ref00503fb0<Object016b9108> *heldA8; /* +0xa8: freed by the destructor */
};

/* derived names: the complete destructor: the block at +0xa8, where there is
 * one, is deleted (the reference in it released, then operator delete) and
 * the pointer cleared; then the base's destructor runs as a tail call.
 * FUN_007d9200, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
DecalPulseRedhot::~DecalPulseRedhot()
{
    if (heldA8 != 0) {
        delete heldA8;
        heldA8 = 0;
    }
}

/* derived name: the record of the class's type (DecalPulseRedhot), left for
 * the root's constructor (`mov rax, [0x5819398]; mov [0x59458a8], rax` before
 * the constructor's call at 0x7d9061) */
extern Type059458a8 *D_5819398;

/* derived name: the creator of DecalPulseRedhot (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest in line */
Object016b9108 *FUN_007d8f60(void *, const Name &name)
{
    void *memory = operator new(sizeof(DecalPulseRedhot));
    D_59458a4.lock();
    D_59458a8 = D_5819398;
    return new (memory) DecalPulseRedhot(name);
}
