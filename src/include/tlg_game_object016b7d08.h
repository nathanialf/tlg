/* src/include/tlg_game_object016b7d08.h: the class whose vtable is at 0x016b7d08 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B7D08_H
#define TLG_GAME_OBJECT016B7D08_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x016b7d08
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x38, which its destructor's body empties by
 * compare-and-swap before the member's own destructor and the base's run.
 * FUN_00bf1b00, slot 1, is the deleting destructor. The other fields are not
 * traced. */
class Object016b7d08 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00bf03a0: the registered ints and the
     * reference zero, then the body's kind 0x22 (AnimationRootMot, regs
     * FUN_00bf0510 0xbf17ad: 0x40 bytes, parent BhvNode) */
    Object016b7d08(const Name &name)
        : Object016b9108Kind(name), linMotion(0), ignoreLinMotion(0), rotMotion(0),
          ignoreRotMotion(0)
    {
        kind = 0x22;
    }

    virtual ~Object016b7d08();

  private:
    int linMotion;                            /* +0x28 */
    int ignoreLinMotion;                      /* +0x2c */
    int rotMotion;                            /* +0x30 */
    int ignoreRotMotion;                      /* +0x34 */
    AtomicRef0045c470<Object016b9108> held38; /* +0x38 (BhvNode) */
};

/* derived name: the type of Object016b7d08 (AnimationRootMot) */
extern Type00503fb0 *D_58b6868;

#endif
