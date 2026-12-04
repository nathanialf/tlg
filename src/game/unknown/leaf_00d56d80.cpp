/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object Object016ba7c0 holds at +0x38: an object of the
 * root class with a buffer at +0x28 (tlg_game_buffer00d650e0.h), reset by
 * FUN_00d56ed0 before the reference is dropped. Its class is not traced. */
struct Source00d56ed0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Buffer00d650e0 buffer28; /* +0x28 */
};

/* derived names: what Object016ba7c0 points to at +0x48: an int at +0x8 that
 * FUN_00d56ed0 sets to 1 before it lets go of it. Not traced further. */
struct Signal00d56ed0 { /* derived name */
    u8 unknown0[0x8];
    int done8; /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16ba7c0
 * (config/vtables.derived.base.txt; its constructor FUN_00d56c70), derived
 * from Object016b9108: a counted reference at +0x38 that FUN_00d56ed0
 * empties by an exchange, a name at +0x40 and a pointer at +0x48, released
 * after its destructor's body has called FUN_00d56ed0 on the object.
 * FUN_00d57040, slot 1, is the deleting destructor. The other fields are
 * not traced. */
class Object016ba7c0 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016ba7c0();

    u8 unknown24[0x14];
    AtomicRef0045c470<Source00d56ed0> held38; /* +0x38 */
    Name name40;                              /* +0x40 */
    Signal00d56ed0 *signal48;                 /* +0x48 */
};

void FUN_00d56ed0(Object016ba7c0 *object); /* derived name */

Object016ba7c0::~Object016ba7c0()
{
    FUN_00d56ed0(this);
}

/* derived name: the object closed (called by its destructor and by
 * FUN_00d5fb70 and FUN_00d61250): the signal at +0x48 set and let go, the
 * held object's buffer reset and the reference to it exchanged for none,
 * then the name dropped */
void FUN_00d56ed0(Object016ba7c0 *object)
{
    if (object->signal48) {
        object->signal48->done8 = 1;
        object->signal48 = 0;
    }
    if (Source00d56ed0 *source = object->held38.get()) {
        source->buffer28.reset();
        object->held38.clear();
    }
    object->name40.release();
}
