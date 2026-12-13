/* src/include/tlg_game_object016bd590.h: the classes whose vtables are at
 * 0x16bd590 and 0x16bd5c8 (game region; docs/TARGETS.md), registered
 * "AnimationCondExpr" and "AnimationCondSet" (type records 0x598c818 and
 * 0x598c820, 0x48 bytes each: FUN_00e01d40 at 0xe026ac, FUN_00e029f0 at
 * 0xe02cb2). derived names throughout. */
#ifndef TLG_GAME_OBJECT016BD590_H
#define TLG_GAME_OBJECT016BD590_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16bd590
 * (config/vtables.derived.base.txt, stored by its constructors FUN_00e01bb0
 * and FUN_00e02850 and by its destructors), derived from Object016b9108: its
 * slots 2 to 4 are the base's. Registered: the conditions at +0x28 (an array
 * of counted references, kind 12), "operator" at +0x40 and "flags" at
 * +0x44. */
class Object016bd590 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e01bb0: the vptr, the array empty (one
     * 16-byte store, the owner index, the lock free), then the operator and
     * the flags zero (one quadword, 0xe01d04) */
    Object016bd590(const Name &name) : Object016b9108(name), operation(0), flags(0) {}

    virtual ~Object016bd590();

  private:
    u8 unknown24[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>>
        conditions; /* +0x28: registered "AnimationCondNode" */
    int operation;  /* +0x40: registered "operator" */
    u32 flags;      /* +0x44: registered "flags" */
};

/* derived names: the class whose vtable is at 0x16bd5c8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e02850
 * after Object016bd590's), with no fields of its own: its destructor is
 * empty and skips its own vptr store, so its complete destructor is
 * Object016bd590's body, folded onto 0xe02ef0 (slot 0 of both vtables), and
 * its deleting one FUN_00e03030 stores Object016bd590's vtable. */
class Object016bd5c8 : public Object016bd590 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e02850: Object016bd590's, then the vptr */
    Object016bd5c8(const Name &name) : Object016bd590(name) {}

    virtual ~Object016bd5c8();
};

extern Type00503fb0 *D_598c818;
extern Type00503fb0 *D_598c820;

#endif
