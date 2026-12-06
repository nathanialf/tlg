/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d3e80.h"

Object016d3e80::~Object016d3e80() {}

#include "tlg_game_collection00214e10.h"
#include "tlg_game_node.h"

/* derived names: a 0x3e0-byte member of Object016bfe58: its destructor clears
 * the count at +0x0 and resets the object at +0x10 before that object's
 * destructor runs (0x13dc589: `mov dword [r15+0xc10], 0`, then FUN_00214e10
 * and FUN_002150c0 on +0xc20), the shape of Collection012ec7e0 at other
 * offsets. The rest is not traced. */
struct Collection013dc4f0 { /* derived name */

    ~Collection013dc4f0()
    {
        count0 = 0;
        FUN_00214e10(&unknown10);
    }

    int count0; /* +0x0 */
    u8 unknown4[0xc];
    Object00214e10 unknown10; /* +0x10 */
    u8 unknown2d0[0x110];
};

/* derived names: the class whose vtable is at 0x16bfe58
 * (config/vtables.derived.base.txt, stored by FUN_00f871d0 FUN_013dc4f0),
 * over Object016d3e80: its destructor stores its own vtable, releases the
 * counted reference at +0x1008, destroys the four members from +0x70 last
 * first, then runs the base's in line. The rest is not traced. */
class Object016bfe58 : public Object016d3e80 /* derived name */
{
  public:
    virtual ~Object016bfe58();

  private:
    Collection013dc4f0 unknown70;  /* +0x70 */
    Collection013dc4f0 unknown450; /* +0x450 */
    Collection013dc4f0 unknown830; /* +0x830 */
    Collection013dc4f0 unknownc10; /* +0xc10 */
    u8 unknownff0[0x18];
    Ref00503fb0<Object016b9108> held1008; /* +0x1008: released by the destructor */
};

/* derived name: FUN_013dc4f0, the base-object destructor (D2): the body is
 * empty; FUN_013dc4d0, slot 1, is the deleting one */
Object016bfe58::~Object016bfe58() {}
