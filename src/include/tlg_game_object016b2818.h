/* src/include/tlg_game_object016b2818.h: the class whose vtable is at 0x016b2818 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2818_H
#define TLG_GAME_OBJECT016B2818_H

#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x016b2818
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x28, which its destructor's body empties by
 * compare-and-swap before the member's own destructor and the base's run.
 * FUN_00a851e0, slot 1, is the deleting destructor; slot 5 runs the node
 * (FUN_00a85200). The other fields are not traced. */
class Object016b2818 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00a84d70: the kind zero before the vptr,
     * the reference null after it (an Ai2BhvRoot: regs, parent BhvNode) */
    Object016b2818(const Name &name) : Object016b9108Kind(name) {}

    virtual ~Object016b2818();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00a85200 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
};

/* derived name: the type of Object016b2818 (Ai2BhvRoot) */
extern Type00503fb0 *D_5828fd8;

#endif
