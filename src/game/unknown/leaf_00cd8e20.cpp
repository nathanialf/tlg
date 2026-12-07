/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_mutex.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"
#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* the type "PhysicsAttributeLib" registers (FUN_00cea8c0, 0xceacbf: size
 * 0x40, its "PhysicsAttribute" references at +0x28) */
extern Type00503fb0 *D_5946578;

/* the answer of the physics attributes' library being loaded
 * (leaf_00ceaf70.cpp) */
int FUN_00ceaf70(); /* derived name */

/* derived names: the object FUN_00cd8e20 sets up: its two mutexes at
 * +0x330 and +0x348, its heap at +0x368, the library of physics attributes
 * at +0x378 (slot 9), a 1 MiB block from the heap at +0x380 (and +0x388)
 * and the 0x80000 at +0x394; slot 9 finishes the set-up. Slot 9 is in the
 * vtables at 0x16b93c8 and 0x16be460 */
class Object00cd8e20 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */
    virtual void slot8(); /* derived name; not traced */
    virtual int slot9();  /* derived name */

    u8 unknown8[0x330 - 0x8];
    Mutex013847e0 lock330; /* +0x330: "_physics" */
    Mutex013847e0 lock348; /* +0x348: "_physicsOp" */
    u8 unknown360[0x8];
    Owner05943280 *heap; /* +0x368 */
    u8 unknown370[0x8];
    AtomicRef0045c470<Object016b9108> attributes; /* +0x378, derived name */
    void *block;                                  /* +0x380 */
    void *cursor;                                 /* +0x388 */
    u8 unknown390[0x4];
    u32 unknown394; /* +0x394 */
};

/* derived name: the object set up under its own heap (the calling thread's
 * heap replaced for the call): the two mutexes made, the 1 MiB block taken
 * from the heap, then slot 9; 1 when all of it succeeded */
int FUN_00cd8e20(Object00cd8e20 *self)
{
    ThreadHeapScope05943280 scope(self->heap);
    if (!self->lock330.create("_physics"))
        return 0;
    if (!self->lock348.create("_physicsOp"))
        return 0;
    void *block = self->heap->slot4(0x100000, 0x20, 1);
    self->block = block;
    self->cursor = block;
    if (!block)
        return 0;
    self->unknown394 = 0x80000;
    return self->slot9() != 0;
}

/* slot 9 (FUN_00cd9000): under the object's heap, the library of physics
 * attributes, the object named "_physattrib_lib" of the type
 * PhysicsAttributeLib (made when there is none), kept at +0x378; 1 when
 * there is one and FUN_00ceaf70 answers */
int Object00cd8e20::slot9()
{
    ThreadHeapScope05943280 scope(heap);
    attributes.set(D_5945a38->object(Name("_physattrib_lib"), D_5946578));
    return attributes.get() ? FUN_00ceaf70() != 0 : 0;
}
