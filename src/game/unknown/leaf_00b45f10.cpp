/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_name.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_array058339c0.h"

extern const char D_15ad598[56];

/* derived names: the class whose vtable is at 0x16b6138
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * its creator FUN_00b45e50). Its complete destructor stores the vtable,
 * runs the class's FUN_00b45f80 on the object, then 0x139b6b0 on its member
 * at +0x28 and 0x134f620 on the one at +0x10 (each an array of
 * tlg_game_object0139b6b0.h, as leaf_00b45590.cpp, with the lock word after
 * it that the constructor clears, +0x24 and +0x3c), then releases its Name
 * at +0xc. It has no base. FUN_00b461f0, slot 1, is the deleting one (the
 * Name's clear dead before operator delete). The destructor is the class's
 * key function, so this file emits the vtable. The other members are not
 * traced. */
class Object016b6138 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b6138() : nameC(D_15ad598, false) {}

    virtual ~Object016b6138();
    void FUN_00b45f80(); /* derived name */

  private:
    Name nameC;                                           /* +0xc */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown10; /* +0x10 */
    Array01343a80<Entry0139b6b0> unknown28;               /* +0x28 */
};

Object016b6138::~Object016b6138()
{
    FUN_00b45f80();
}

/* derived name: the references of the shared array at 0x58339c0 dropped and
 * its block let go, then the object's own at +0x10 */
void Object016b6138::FUN_00b45f80()
{
    D_58339c0.clear();
    unknown10.clear();
}

/* derived name: a new object of the class (called from FUN_001bd010) */
Object016b6138 *FUN_00b45e50() /* derived name */
{
    return new Object016b6138;
}
