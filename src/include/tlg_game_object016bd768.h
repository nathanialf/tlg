/* src/include/tlg_game_object016bd768.h: the class whose vtable is at 0x016bd768 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD768_H
#define TLG_GAME_OBJECT016BD768_H

#include "tlg_types.h"
#include "tlg_game_cache0138e140.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16bd768
 * (config/vtables.derived.base.txt, stored by FUN_00e0eb00 FUN_00e0ee10), derived
 * from Object016b9108: its slots 2 to 4 are the base's, slot 5 runs the
 * children in turn (FUN_00e0efb0), slot 6 is FUN_00c1b350. Its own fields from
 * +0x24 are traced only where its destructor tears them down (the array of
 * counted references at +0x28); the rest are not traced. */
class Object016bd768 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0eb00: the kind zero before the vptr,
     * the array cleared with its owner index and lock, then the body's kind
     * 4 (BhvSelector, parent BhvNode) */
    Object016bd768(const Name &name) : Object016b9108Kind(name)
    {
        kind = 4;
    }

    virtual ~Object016bd768();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00e0efb0 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    /* +0x28: emptied by the destructor's body */
    Array01343a80<Ref00503fb0<Object016b9108>> references28;
};

/* derived name: the type of Object016bd768 (BhvSelector) */
extern Type00503fb0 *D_598ca88;

#endif
