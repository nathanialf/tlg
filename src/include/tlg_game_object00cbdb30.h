/* src/include/tlg_game_object00cbdb30.h: the class whose vtable is at 0x16b9190 and whose
 * complete destructor is 0xcbdb30 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT00CBDB30_H
#define TLG_GAME_OBJECT00CBDB30_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16b9190
 * (config/vtables.derived.base.txt, the class named for its complete
 * destructor 0xcbdb30 as that row names it, D15; stored by FUN_00cbd730 FUN_00cbdb30 FUN_00d00a40), derived from
 * Object016b85e0 (the class whose destructor is 0xc55550): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced only where its destructor FUN_00cbdb30 tears them
 * down (the counted reference at +0x238, the arrays at +0x290, +0x278, +0x260, +0x248) and where its creator
 * FUN_00cbd730 stores them; 0x2b0 bytes (`mov edi, 0x2b0` before operator new there). */
class Object00cbdb30 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00cbd730 (leaf_00cbd730.cpp): the base's
     * constructor 0xc55320 a call, the vptr, then the members in their order
     * (0xcbd83d to 0xcbd95a) */
    Object00cbdb30(const Name &name)
        : Object016b85e0(name), unknown240(0), unknown2a8(0.0f), score(0.0f)
    {
    }

    virtual ~Object00cbdb30();

    /* +0x238: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped); exchanged
     * by FUN_00cbdeb0 (`lock cmpxchg`). FUN_00cbd9b0 reads it as a component:
     * flag 1 of its +0x38 set and its node at +0x28 copied from. Registered
     * "RenderExt" (regs.txt, OccluderVolume at 0x5945a40) */
    AtomicRef0045c470<Object016b9108> held238;
    int unknown240; /* +0x240: cleared by FUN_00cbd9b0 */

  private:
    u8 unknown244[0x4];
    /* +0x248, +0x260, +0x278, +0x290: four arrays, each made empty by the
     * creator (16 zero bytes, the owner's index, the lock free) and its block
     * released by the destructor (`mov rax, [rbx+0x248]; ... cmp ecx, 0xa`,
     * the trivial elements' path); the elements not traced */
    Array01343a80<u32> values248;
    Array01343a80<u32> values260;
    Array01343a80<u32> values278;
    Array01343a80<u32> values290;

  protected:
    float unknown2a8; /* +0x2a8: zero from the creator, 0.01 from Portal's (FUN_00d00a40) */

  private:
    /* +0x2ac: registered "score"; zero from the creator (one 8-byte store
     * with +0x2a8) */
    float score;
};

void FUN_00cbd9b0(Object00cbdb30 *object);

#endif
