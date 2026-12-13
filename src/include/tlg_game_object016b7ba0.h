/* src/include/tlg_game_object016b7ba0.h: the class whose vtable is at 0x016b7ba0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B7BA0_H
#define TLG_GAME_OBJECT016B7BA0_H

#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b7ba0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00bea370
 * and its complete destructor FUN_00beae10), derived from Object016b9108:
 * a Name at +0x28 and an array of counted references at +0x30. The
 * destructor clears the pointer at +0x30 of each object the array refers
 * to, then empties the array to no capacity; then the members are torn
 * down, last first, and the base's destructor is inlined (its vptr store,
 * then the two names). FUN_00beb030, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable.
 * The other fields are not traced. */
class Object016b7ba0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00bea370: the kind zero before the vptr,
     * source null, the array cleared with its owner index and lock, then
     * the body's priority 1 (AnimationInput, regs FUN_00bea510 0xbeac65:
     * 0x48 bytes, parent BhvNode) */
    Object016b7ba0(const Name &name) : Object016b9108Kind(name)
    {
        priority = 1;
    }

    virtual ~Object016b7ba0();

  private:
    Name source;  /* +0x28: registered */
    u32 priority; /* +0x2c: registered */
    /* +0x30 (FlowPlug) */
    Array01343a80<Ref00503fb0<Object016b9108>> children;
};

/* derived name: the type of Object016b7ba0 (AnimationInput) */
extern Type00503fb0 *D_58b65e0;

#endif
