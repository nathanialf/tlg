/* src/include/tlg_game_object016b91f0.h: the class whose vtable is at
 * 0x16b91f0 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B91F0_H
#define TLG_GAME_OBJECT016B91F0_H

#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b8b70.h"

/* derived names: the class whose vtable is at 0x16b91f0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00cc9fa0
 * and its complete destructor FUN_00cca6c0), derived from Object016b8b70:
 * five arrays of counted references from +0x1e8 and a polymorphic object
 * it owns at +0x5b0. The destructor empties the arrays to no capacity
 * (FUN_0138c8d0, first to last) and deletes the object (slot 1 behind a
 * null test); then the arrays are torn down, last first, and the base's
 * destructor 0xc9b6e0 runs as a tail call. FUN_00cca790, slot 1, is the
 * deleting one. The destructor is the class's key function, so leaf_00cca6c0.cpp
 * emits the vtable. The other members are not traced. */
class Object016b91f0 : public Object016b8b70 /* derived name */
{
  public:
    Object016b91f0(const Name &name); /* FUN_00cc9fa0, not written */
    virtual ~Object016b91f0();

  private:
    Object0134f620 array1e8; /* +0x1e8 */
    Object0134f620 array200; /* +0x200 */
    Object0134f620 array218; /* +0x218 */
    Object0134f620 array230; /* +0x230 */
    Object0134f620 array248; /* +0x248 */
    u8 unknown260[0x350];
    Object016b9108 *owned5b0; /* +0x5b0: deleted by the destructor */
    u8 unknown5b8[0x18];      /* to the registered 0x5d0 bytes ("ParticleMaterialDefinition") */
};

#endif
