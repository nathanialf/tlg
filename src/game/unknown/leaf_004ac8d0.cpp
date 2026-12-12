/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_target004ad600.h"

/* derived names: slot 8 of the vtable at 0x16a9fe8: the target's counted
 * reference given up (FUN_004ab640), the two arrays emptied as
 * "Marker.clearlaunch.enter" does (FUN_004ad6b0: the pointers at +0x1d0
 * cleared, the objects at +0x1b8 deleted), then, when the flag at +0x1e8 is
 * set, the manager's count at +0xc4 lowered (and FUN_004aebc0 called) if
 * it is not zero, and the flag cleared */
inline void Object016a9fe8::slot8()
{
    FUN_004ab640(this);
    int count = unknown1d0.size();
    for (int i = 0; i < count; i++)
        unknown1d0[i] = 0;
    unknown1d0.removeAll();
    count = unknown1b8.size();
    for (int i = 0; i < count; i++) {
        delete unknown1b8[i];
        unknown1b8[i] = 0;
    }
    unknown1b8.removeAll();
    if (unknown1e8) {
        Manager004ae010 *manager = D_57c9390->unknown38->unknown900->unknown88;
        if (manager->unknownC4) {
            --manager->unknownC4;
            FUN_004aebc0(manager);
        }
        unknown1e8 = false;
    }
}

/* the registered SoldierSpellBulletConfig (the type at D_57d76f8, size
 * 0x90, FUN_00490100); its fields are not traced */
class SoldierSpellBulletConfig
{
  public:
    /* one made from the registry under the empty name (FUN_00cbc5a0, mode
     * 1): the name's temporary ends here */
    static Object016b9108 *make() /* derived name */
    {
        return FUN_00cbc5a0(D_5945a38, D_57d76f8, Name(), 1);
    }
};

/* derived names: the constructor (0x4aad20): the members made empty in
 * order, then each of the four references set to an object of the type at
 * D_57d76f8 that the owner at D_5945a38 makes (FUN_00cbc5a0 with an empty
 * name and mode 1), then the flag, the two floats and the second flag
 * cleared (0x4aaf7c) */
// The object expression is evaluated before make(), so the reference's address is formed above the call
// (0x4aaeb7 `lea r14, [r15+r13*8+0xe8]`); the name's temporary ends inside make() (cookbook 4240).
Object016a9fe8::Object016a9fe8(const Name &name) : Object01343880(name)
{
    for (int i = 0; i < 4; i++)
        fires[i].set(SoldierSpellBulletConfig::make());
    unknown1a8 = false;
    unknown1ac = 0.0f;
    unknown1b0 = 0.0f;
    unknown1e8 = false;
}

/* derived names: the complete destructor (FUN_004aafd0; FUN_004ab770, slot
 * 1, the deleting one): slot 8 run on the object (inlined: the vptr just
 * stored names it), then the members released, last first, and the base's
 * destructor inlined (its vptr store, then the two names). The destructor
 * is the class's key function, so this file emits the vtable. */
Object016a9fe8::~Object016a9fe8()
{
    slot8();
}
