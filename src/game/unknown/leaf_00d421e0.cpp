/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_value00c36880.h"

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
