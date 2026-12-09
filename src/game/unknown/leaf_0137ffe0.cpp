/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"

/* the five references' destructor is instantiated once, in
 * leaf_01346b00.cpp (the base's copy, 0x1346b00): a call here when the unit
 * is optimised, so the loop over the five is unrolled over calls the link
 * inlines (FUN_01380010's five releases in line) */
extern template AtomicRef0045c470<Object016b9108>::~AtomicRef0045c470();

/* derived names: the class whose vtable is at 0x16ccf60
 * (config/vtables.derived.base.txt, stored by FUN_00969990 and
 * FUN_01380010), over Class137ba70 (tlg_game_multibase.h): its destructor
 * stores the three vptrs, releases five counted references from +0x40,
 * the last first, then holds the bases' (Object016cc450's reference at
 * +0x38, the root's names). The rest is not traced. */
class Object016ccf60 : public Class137ba70 /* derived name */
{
  public:
    virtual ~Object016ccf60();

  private:
    AtomicRef0045c470<Object016b9108> unknown40[5]; /* +0x40 */
};

/* derived name: FUN_01380010, the base-object destructor (D2): the body is
 * empty. FUN_0137fff0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016ccf60::~Object016ccf60() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0137ffe0(Object016ccf60 *self) /* derived name */
{
    self->Object016ccf60::~Object016ccf60();
}
