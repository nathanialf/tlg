/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_value00c36880.h"

struct Object05938c40; /* derived name: the game object (tlg_game_object01388080.h) */
extern Object05938c40 *D_5938c40;

/* derived name: an object of the type at 0x59488e8 made under the name and
 * set up, kept in the game's next slot (leaf_00c36880.cpp) */
Value00c36880 *FUN_00c36880(Object05938c40 *owner, const Name &name, int mode, int width,
                            int height, int unknown54, AtomicRef0045c470<Object016b9108> reference);

/* derived names: the class whose vtable is at 0x16ba2a0
 * (config/vtables.derived.base.txt; its constructor FUN_00c82620): two
 * counted references at +0x60 and +0x68 and two arrays of references at
 * +0x70 and +0x88, torn down after its destructor's body has called
 * FUN_00d42320 on the object. FUN_00d42860, slot 1, is the deleting
 * destructor. The other fields are not traced. */
class Object016ba2a0 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016ba2a0();

    /* FUN_00d42880 (called by the constructor FUN_00c82620): emptied by
     * FUN_00d42320, then the object FUN_00c36880 makes in mode 1 under the
     * name (a copy of it, the empty name for none) held at +0x60, the
     * reference at +0x68 and the int at +0xa0; 1 */
    int FUN_00d42880(const char *name, int width, int height, int unknown54,
                     Object016b9108 *reference, int unknowna0); /* derived name */

  private:
    u8 unknownc[0x54];
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    Object0134f620 unknown70;           /* +0x70 */
    Object0134f620 unknown88;           /* +0x88 */
    int unknowna0;                      /* +0xa0: set by FUN_00d42880 */
};

void FUN_00d42320(Object016ba2a0 *object); /* derived name */

Object016ba2a0::~Object016ba2a0()
{
    FUN_00d42320(this);
}

// NONMATCHING: 619 bytes as the base in a mini with leaf_00c36880.cpp (the name's index and the empty
// reference forwarded across FUN_00c36880 as the link knows it; 747 single-unit), every call, store and
// branch the base's; left: the registers across the interning: the base spills the three ints at the
// entry and keeps the hash and then the index in r15d, this build keeps two of the ints in ebx and r13d
// and spills the hash across strlen (2 compiles)
int Object016ba2a0::FUN_00d42880(const char *name, int width, int height, int unknown54,
                                 Object016b9108 *reference, int unknowna0)
{
    FUN_00d42320(this);
    held60.set(FUN_00c36880(D_5938c40, Name(Name::intern(name)), 1, width, height, unknown54,
                            AtomicRef0045c470<Object016b9108>()));
    held68.set(reference);
    this->unknowna0 = unknowna0;
    return 1;
}
