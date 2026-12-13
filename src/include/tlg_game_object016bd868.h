/* src/include/tlg_game_object016bd868.h: the class whose vtable is at 0x016bd868 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016BD868_H
#define TLG_GAME_OBJECT016BD868_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16bd868
 * (config/vtables.derived.base.txt; stored by FUN_00e0fda0), derived from
 * Object016b9108: a Name at +0x2c and a counted reference at +0x50, which
 * its destructor's body empties by compare-and-swap before the members' own
 * destructors (the reference's, then the Name's) and the base's run.
 * FUN_00e10260, slot 1, is the deleting destructor. The other fields are
 * not traced. */
class Object016bd868 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0fda0: the kind zero before the vptr,
     * every field zero after it (two overlapping 32-byte stores over +0x28
     * to +0x57; BhvSetData, regs FUN_00e03660 0xe086c7: 0x58 bytes, parent
     * BhvNode) */
    Object016bd868(const Name &name)
        : Object016b9108Kind(name), delay(0.0f), s32(0), u32(0), s64(0), u64(0), f32(0.0f),
          unknown4c(0)
    {
    }

    virtual ~Object016bd868();

  private:
    float delay;                              /* +0x28: registered */
    Name source;                              /* +0x2c: registered */
    int s32;                                  /* +0x30: registered */
    unsigned u32;                             /* +0x34: registered */
    long s64;                                 /* +0x38: registered */
    unsigned long u64;                        /* +0x40: registered */
    float f32;                                /* +0x48: registered */
    int unknown4c;                            /* +0x4c: zero from the constructor; not traced */
    AtomicRef0045c470<Object016b9108> held50; /* +0x50 (BhvNode) */
};

/* derived name: the type of Object016bd868 (BhvSetData) */
extern Type00503fb0 *D_598cae8;

#endif
