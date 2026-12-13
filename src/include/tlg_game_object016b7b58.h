/* src/include/tlg_game_object016b7b58.h: the class whose vtable is at 0x016b7b58 (game region;
 * docs/TARGETS.md). The registered fields' names are noted; the others are
 * derived. */
#ifndef TLG_GAME_OBJECT016B7B58_H
#define TLG_GAME_OBJECT016B7B58_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108kind.h"
#include "tlg_game_object00c19c80.h"

/* derived names: the class whose vtable is at 0x16b7b58
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00be8ca0
 * and its destructor FUN_00be9e30), derived from Object016b9108: its slots
 * 2 to 4 are the base's, slot 5 FUN_00bea1f0 and slot 6 FUN_00c1b350. Its
 * fields are traced where the destructor tears them down: a reference
 * another thread may replace at +0x28, four arrays of counted references
 * from +0x30 (each torn down by 0x134f620) and two references at +0x98 and
 * +0xa0. */
class Object016b7b58 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00be8ca0 (AnimationGraph, regs FUN_00be8ef0
     * 0xbe9c7f: 0xa8 bytes, parent BhvNode): the kind zero, the shared
     * reference and the four arrays empty (each with its owner index and
     * its lock), the two references empty, then the body's kind 0x20 and
     * the editing version zero (0xbe8ea8, 0xbe8eaf) */
    Object016b7b58(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x20;
        editingVer = 0;
    }

    virtual ~Object016b7b58();
    virtual void slot5(Holder00c19e60 *context); /* derived name; FUN_00bea1f0 */
    virtual void slot6();                        /* derived name; FUN_00c1b350, not traced */

  private:
    AtomicRef0045c470<Object016b9108> shared28;         /* +0x28: registered BhvNode */
    Array01343a80<Ref00503fb0<Object016b9108>> array30; /* +0x30: registered AnimationInput */
    Array01343a80<Ref00503fb0<Object016b9108>> array48; /* +0x48: registered BhvNode */
    Array01343a80<Ref00503fb0<Object016b9108>> array60; /* +0x60: registered FlowPlug */
    Array01343a80<Ref00503fb0<Object016b9108>> array78; /* +0x78 */
    u32 editingVer;                                     /* +0x90 */
    Ref00503fb0<Object016b9108> held98;                 /* +0x98: registered refAssociationDatas */
    Ref00503fb0<Object016b9108> heldA0; /* +0xa0: registered MultipleAnimationDataBind */
};

#endif
