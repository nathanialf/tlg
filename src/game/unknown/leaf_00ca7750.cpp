/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_table00ca41c0.h"

/* derived names: the type of the object FUN_00ca7750 makes and the type
 * whose name it is registered under */
extern Type00503fb0 *D_59455b0; /* derived name */
extern Type00503fb0 *D_59455a0; /* derived name */

/* derived name: the object made with the type D_59455b0 points to; its slot
 * 5 is not traced */
class Object059455b0 : public Object016b9108 /* derived name */
{
  public:
    /* made with no name (mode 0) */
    static Object059455b0 *create() /* derived name */
    {
        return static_cast<Object059455b0 *>(FUN_00cbc5a0(D_5945a38, D_59455b0, Name(), 0));
    }

    virtual void slot5(); /* derived name */
};

/* derived name: makes the object of the type D_59455b0 points to (no name,
 * mode 0), calls its slot 5 and registers it in the table of counted
 * objects (+0xf8 of the object at 0x5938c40, FUN_00c32940 passes it) under
 * the name of the type D_59455a0 points to; 1 */
// NONMATCHING: 273 bytes against 292 in a mini with leaf_00cbc5a0.cpp (single-unit the empty name's
// release stays): the base reads the reference neither again after the add (`mov qword [rbp-0x30], 0`
// with the count's address kept in rbx across the call, the object in r12) nor tests it, which needs
// the add's body (0x900820, not written) in the module, its reference parameter known read-only
int FUN_00ca7750(Table00ca41c0 *objects) /* derived name */
{
    Object059455b0 *object = Object059455b0::create();
    object->slot5();
    const Name &name = D_59455a0->name;
    AtomicRef0045c470<Object016b9108> reference(object);
    objects->add(name, name.index, reference);
    return 1;
}
