/* src/include/tlg_game_object016bde38.h: the class whose vtable is at 0x016bde38 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016BDE38_H
#define TLG_GAME_OBJECT016BDE38_H

#include "tlg_game_object016b9108kind.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16bde38
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e636b0
 * and its destructor 0xe63820), over Object016b9108: two names at +0x28
 * and +0x2c, a pointer at +0x30 and a counted reference another thread may
 * replace at +0x38. Their meaning is not traced. */
class Object016bde38 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00e636b0: the kind zero before the vptr,
     * the two names, the pointer and the reference zero after it (FlowPlug,
     * regs FUN_00e5fd10 0xe6273b: 0x40 bytes, parent BhvNode) */
    Object016bde38(const Name &name) : Object016b9108Kind(name), unknown30(0) {}

    virtual ~Object016bde38();

  private:
    Name source;                              /* +0x28: registered */
    Name destination;                         /* +0x2c: registered */
    void *unknown30;                          /* +0x30: registered as a BhvNode */
    AtomicRef0045c470<Object016b9108> held38; /* +0x38 (BhvNode) */
};

/* derived name: the type of Object016bde38 (FlowPlug) */
extern Type00503fb0 *D_5a8cc38;

#endif
