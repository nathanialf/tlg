/* src/include/tlg_game_object016ae630.h: the class whose vtable is at
 * 0x16ae630 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE630_H
#define TLG_GAME_OBJECT016AE630_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_effectrenderer.h"
#include "tlg_game_mutex.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_shared.h"

/* derived names: a node of the list at +0x298 of Object016ae630, 0x10
 * bytes: a reference and the next node. The constructor makes the first
 * node empty (`mov edi, 0x10` before operator new, a 16-byte zero store,
 * the pointer stored at +0x298 and +0x2a0); the destructor's body walks
 * the list from +0x298, emptying each reference by compare-and-swap before
 * the node is deleted */
struct Node00814e10 {                            /* derived name */
    AtomicRef0045c470<Object016b9108> reference; /* +0x0 */
    Node00814e10 *next;                          /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16ae630
 * (config/vtables.derived.base.txt, stored by FUN_00814b80 FUN_00814e10),
 * 0x310 bytes (`mov edi, 0x310` before operator new in its creator
 * FUN_00814b80, which builds it in line after the creation lock), derived
 * from Object016b85e0 (`call 0xc55320` first, the tail call to 0xc55550
 * last). Its complete destructor FUN_00814e10 calls FUN_00815210, destroys
 * the mutex at +0x2a8 and deletes the list's nodes, then the members'
 * destructors run last first and the base's as a tail call; FUN_008153d0,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so its file (leaf_00814e10.cpp) emits the vtable. Registered
 * "ElectricityEffectManager" (FUN_001bd010, FUN_00cbb0e0 at 0x1c2f52: the
 * parent "EffectRenderer", the size 0x310): EffectRenderer's two fields are
 * stored before the vptr (0x814c98, 0x814ca2). */
class Object016ae630 : public EffectRenderer /* derived name */
{
  public:
    /* inlined in the creator FUN_00814b80 after the base's constructor
     * (0xc55320): the members in their order, bit 2 of the flags set, then
     * the list's first node made empty and held at both ends (0x814da6 to
     * 0x814dd0) */
    Object016ae630(const Name &name) : EffectRenderer(name), unknown240(), shared2f0(0)
    {
        flags |= 4;
        tail = head = new Node00814e10();
    }

    virtual ~Object016ae630();

    u8 unknown240[0x30];
    SharedRef00901550<JsUnknown> shared270; /* +0x270 */
    u8 unknown278[0x8];
    Array01343a80<Ref00503fb0<Object016b9108>> references280; /* +0x280 */
    Node00814e10 *head;                                       /* +0x298 */
    Node00814e10 *tail;                                       /* +0x2a0 */
    Mutex013847e0 mutex;                                      /* +0x2a8 */
    /* +0x2c0: emptied by compare-and-swap in FUN_00815210 */
    AtomicRef0045c470<Object016b9108> reference2c0;
    Ref00503fb0<Object016b9108> reference2c8; /* +0x2c8 */
    Ref00503fb0<Object016b9108> reference2d0; /* +0x2d0 */
    Array01343a80<u32> values2d8;             /* +0x2d8: elements not traced */
    /* +0x2f0: released and cleared by FUN_00815210, not by the destructor */
    JsUnknown *shared2f0;
    Array01343a80<Ref00503fb0<Object016b9108>> references2f8; /* +0x2f8 */
};

/* the first call of Object016ae630's destructor: it locks the mutex at
 * +0x2a8, then drops the references held in the array at +0x280 whose
 * count is 1 (FUN_008153f0), clears +0x23c, releases +0x2f0 and +0x270,
 * empties +0x2c0 and unlocks */
void FUN_00815210(Object016ae630 *object);

#endif
