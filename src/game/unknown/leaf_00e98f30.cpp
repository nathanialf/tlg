/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b93f8.h"

class Object016be490;
extern Object016be490 *D_5a8dbc0; /* the class's one object */

/* derived names: the class whose vtable is at 0x16be490
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e98bf0
 * and its destructors FUN_00e98f30 and FUN_00e990f0), derived from
 * Object016b93f8: six arrays from +0x418 whose elements need no destructor.
 * The one object of the class is the one D_5a8dbc0 points at: its
 * destructor clears that pointer first, then the arrays are released, last
 * first, and the base's destructor (FUN_00cd8720) runs as a tail call. The
 * destructor is the class's key function, so this file emits the vtable;
 * FUN_00e990f0, slot 1, is the deleting one. */
class Object016be490 : public Object016b93f8 /* derived name */
{
  public:
    /* the 0x38 bytes before the arrays cleared, the arrays empty, and the
     * object made the class's one (`mov [D_5a8dbc0], rbx` at 0xe98d91, last) */
    Object016be490() : unknown3e0()
    {
        D_5a8dbc0 = this;
    }

    virtual ~Object016be490();

  private:
    u8 unknown3d0[0x10];
    void *unknown3e0[7];         /* +0x3e0: null from the constructor; not traced */
    Array05943280<u32> array418; /* +0x418 */
    Array05943280<u32> array430; /* +0x430 */
    Array05943280<u32> array448; /* +0x448 */
    Array05943280<u32> array460; /* +0x460 */
    Array05943280<u32> array478; /* +0x478 */
    Array05943280<u32> array490; /* +0x490 */
};

Object016be490::~Object016be490()
{
    D_5a8dbc0 = 0;
}

/* derived name: makes the class's one object (0x4a8 bytes; the base's
 * constructor FUN_00cd7ee0 called, this class's own in line) and hands it
 * back */
// NONMATCHING: a MODULE-ONLY shape, not measured in the module: the arrays' heap index is a call single-unit
// (currentHeapIndex, leaf_0139e0d0.cpp; 211 bytes for 432). In a probe unit with the index's body 305 bytes: the
// thread's heap is read once for the six arrays, where the base reads it again for each (`mov rax, fs:[0]; add
// rax, [D_16dc090's slot]; mov rax, [rax]` six times, ecx and r14d in turn) and stores a zero at +0x14 of each
// array (`mov dword [rbx + 0x42c], 0`), as the constructor 0x10644d0 does for its base's arrays.
Object016be490 *FUN_00e98bf0() /* derived name */
{
    return new Object016be490;
}
