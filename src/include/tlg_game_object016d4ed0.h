/* src/include/tlg_game_object016d4ed0.h: the class whose vtable is at 0x16d4ed0
 * and the class over it whose vtable is at 0x16d4f90 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D4ED0_H
#define TLG_GAME_OBJECT016D4ED0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

class Object016d3ef8;
struct Link013eb270;
struct Frame013eb270;

/* derived names: the class whose vtable is at 0x16d4ed0
 * (config/vtables.derived.base.txt): ten slots, no base that its destructor
 * shows; the shape of Object016d5050 (leaf_013ed250.cpp). Its fields are
 * traced only where the destructor tears them down: a counted reference at
 * +0x10 (tlg_game_node.h's Ref00503fb0). The object's own class is not
 * traced. The destructor is in leaf_013ed390.cpp. */
class Object016d4ed0 /* derived name */
{
  public:
    virtual ~Object016d4ed0();
    virtual void slot2(); /* derived name; FUN_013eb210, not traced */
    virtual void slot3(); /* derived name; FUN_0002abc0, not traced */
    virtual void slot4(); /* derived name; FUN_000042d0, not traced */
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    /* the node at +0x10 placed at a joint's frame relative to its fade
     * entry, when its parent is the link's joint (leaf_013ed390.cpp) */
    virtual void FUN_013eb270(Object016d3ef8 *fade, const Link013eb270 *link,
                              const Frame013eb270 *frame); /* derived name */
    virtual void slot7(); /* derived name; FUN_013eb510, not traced */
    virtual void slot8(); /* derived name; FUN_013eb1f0, not traced */
    virtual void slot9(); /* derived name; FUN_00013e90, not traced */

  private:
    u8 unknown8[0x8];
    Ref00503fb0<Object016b85e0> held10; /* +0x10: a scene node, released by the destructor */
};

/* derived names: the class whose vtable is at 0x16d4f90
 * (config/vtables.derived.base.txt, stored by FUN_00fe9df0 and by its
 * destructor FUN_013ed3c0, leaf_013ed390.cpp): Object016d4ed0's ten slots with the
 * destructors and slot 8 (FUN_013eb660) its own. One more counted reference
 * at +0x20, which slot 8 hands FUN_009f0260 (leaf_013eb660.cpp) and the
 * destructor releases before the base's. What it refers to is not traced. */
class Object016d4f90 : public Object016d4ed0 /* derived name */
{
  public:
    virtual ~Object016d4f90();
    virtual void slot8(); /* derived name; FUN_013eb660 */

  private:
    u8 unknown18[0x8];
    Ref00503fb0<Object016b9108> held20; /* +0x20: released by the destructor */
};

#endif
