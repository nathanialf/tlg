/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16bd620
 * (config/vtables.derived.base.txt; stored by its creator FUN_00e0d610 and
 * its destructor FUN_00e0d770), derived from Object016b9108: 0x30 bytes
 * (`mov edi, 0x30` before operator new in the creator), an int at +0x24
 * and a counted reference at +0x28, both zero from the constructor. Slot 5
 * is the empty body FUN_00e0d930 (leaf_00e0d930.cpp), slot 6 0xc1b350, not
 * traced. */
class Object016bd620 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016bd620();
    virtual void slot5(); /* derived name; 0xe0d930 */
    virtual void slot6(); /* derived name; 0xc1b350, not traced */

  private:
    int unknown24;                            /* +0x24 */
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
};

/* FUN_00e0d770 (slot 0): the reference emptied by compare-and-swap, then
 * the members and the base torn down (the reference's plain release, the
 * root's vptr and its two names); FUN_00e0d910, slot 1, the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
Object016bd620::~Object016bd620()
{
    held28.clear();
}
