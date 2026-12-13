/* src/include/tlg_game_object016bd4a0.h: the class whose vtable is at 0x016bd4a0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016BD4A0_H
#define TLG_GAME_OBJECT016BD4A0_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16bd4a0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00dfd980
 * and its destructor FUN_00dfe420), derived from Object016b9108: its slots
 * 2 to 4 are the base's, slot 5 FUN_00c1b340 and slot 6 FUN_00c1b350. Its
 * fields are traced where the destructor tears them down: three references
 * another thread may replace, at +0x28, +0x30 and +0x38. */
class Object016bd4a0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00dfd980: the three references null, then
     * the body's kind 0x25 (AnimationAdd2, regs FUN_00dfdaf0 0xdfe27d: 0x40
     * bytes, parent BhvNode) */
    Object016bd4a0(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x25;
    }

    virtual ~Object016bd4a0();
    virtual void slot5(); /* derived name; FUN_00c1b340, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    AtomicRef0045c470<Object016b9108> shared28; /* +0x28 (BhvNode) */
    AtomicRef0045c470<Object016b9108> shared30; /* +0x30 (BhvNode) */
    AtomicRef0045c470<Object016b9108> shared38; /* +0x38 (BhvNode) */
};

/* derived name: the type of Object016bd4a0 (AnimationAdd2) */
extern Type00503fb0 *D_598c610;

#endif
