/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d30f0.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16c1d50
 * (config/vtables.derived.base.txt, stored by FUN_012010e0 and FUN_01478390):
 * thirteen slots. Its fields are traced where the destructor tears them
 * down and the constructor FUN_012010e0 makes them: four names at +0x10 and
 * a fifth at +0x24, three arrays of 16-byte vectors at +0xf0 (the
 * constructor sizes them 5, 2 and 2), and the object of the vtable at
 * 0x16d3750 at +0x260. The rest is not traced. */
class Object016c1d50 /* derived name */
{
  public:
    virtual ~Object016c1d50();
    virtual void slot2();  /* derived name: 0x1af750; not traced */
    virtual void slot3();  /* derived name: 0x1201960; not traced */
    virtual void slot4();  /* derived name: 0x1af750; not traced */
    virtual void slot5();  /* derived name: 0x1af750; not traced */
    virtual void slot6();  /* derived name: 0x1af750; not traced */
    virtual void slot7();  /* derived name: 0x1202a80; not traced */
    virtual void slot8();  /* derived name: 0x1203d30; not traced */
    virtual void slot9();  /* derived name: 0x7fac0; not traced */
    virtual void slot10(); /* derived name: 0x1477ef0; not traced */
    virtual void slot11(); /* derived name: 0x42d0; not traced */
    virtual void slot12(); /* derived name: 0x1477a70; not traced */

  private:
    void *owner8; /* +0x8: the constructor's argument */
    Name name10;  /* +0x10 */
    Name name14;  /* +0x14 */
    Name name18;  /* +0x18 */
    Name name1c;  /* +0x1c */
    int unknown20;
    Name name24; /* +0x24 */
    u8 unknown28[0xc8];
    Array05943280<Vec4> vectorsF0;  /* +0xf0 */
    Array05943280<Vec4> vectors108; /* +0x108 */
    Array05943280<Vec4> vectors120; /* +0x120 */
    u8 unknown138[0x128];
    Object013d30f0 member260; /* +0x260 */
};

/* derived name: FUN_01478390, the base-object destructor (D2): the body is
 * empty; the members are destroyed last to first (the member at +0x260 and
 * the arrays' blocks released, the five names dropped). FUN_01478160, slot
 * 1, is the deleting one. The destructor is the class's key function, so
 * this file emits the vtable. */
Object016c1d50::~Object016c1d50() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01478150(Object016c1d50 *self) /* derived name */
{
    self->Object016c1d50::~Object016c1d50();
}
