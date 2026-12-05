/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_base016cbbf8.h"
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
 * (config/vtables.derived.base.txt; its constructor FUN_00d56c70, below),
 * derived from Object016b9108, Base016d2068 (tlg_game_base016cbbf8.h) its
 * second base at +0x28: a counted reference at +0x38 that FUN_00d56ed0
 * empties by an exchange, a name at +0x40 and a pointer at +0x48, released
 * after its destructor's body has called FUN_00d56ed0 on the object.
 * FUN_00d57040, slot 1, is the deleting destructor. 0x50 bytes (`mov edi,
 * 0x50` in its creator FUN_00d56b10); the type registration names +0x38
 * "SoundBuffer" and +0x40 "streamResource". */
class Object016ba7c0 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    Object016ba7c0(const Name &name);
    virtual ~Object016ba7c0();

    AtomicRef0045c470<Source00d56ed0> held38; /* +0x38 */
    Name name40;                              /* +0x40 */
    Signal00d56ed0 *signal48;                 /* +0x48 */
};

void FUN_00d56ed0(Object016ba7c0 *object); /* derived name */

/* derived names: the object at 0x5938c40 holds at +0x100 the list the
 * constructor below adds its object to (FUN_00d62e30) */
struct List00d62e30; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    List00d62e30 *unknown100; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

/* derived name: adds a counted reference to the list, as FUN_00ce22e0
 * (leaf_00ce22e0.cpp); the reference is passed by value (a temporary at
 * [rbp-0x28]) */
void FUN_00d62e30(List00d62e30 *list, AtomicRef0045c470<Object016b9108> object);

/* derived name: the constructor (FUN_00d56c70): the base built from the
 * name, the second base and the members cleared, then the object adds a
 * reference to itself to the list the object at 0x5938c40 holds at +0x100
 * (Object016d1e20's shape, leaf_00ceae70.cpp). Its creator FUN_00d56b10
 * calls it. */
// NONMATCHING: FUN_00d56c70: the base splits the call at the null test of `this` (the reference handed to FUN_00d62e30 stays known after the call, so its release folds to `this`), as Object016d1e20's constructor does only in the whole module, where its callee FUN_00ce22e0 is defined; FUN_00d62e30 is a creation-lock list add (D88 class) not in the module. Lead (not compiled): the callee's definition (FunctionAttrs on the by-value reference).
Object016ba7c0::Object016ba7c0(const Name &name)
    : Object016b9108(name), held38(), name40(), signal48(0)
{
    FUN_00d62e30(D_5938c40->unknown100, AtomicRef0045c470<Object016b9108>(this));
}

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
