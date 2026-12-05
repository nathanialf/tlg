/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x016bd6d8
 * (config/vtables.derived.base.txt), derived from Object016b9108: a counted
 * reference at +0x30, which its destructor's body empties by
 * compare-and-swap before the member's own destructor and the base's run.
 * FUN_00e0e300, slot 1, is the deleting destructor. 0x38 bytes (`mov edi,
 * 0x38` in its creator FUN_00e0df10); the type registration names +0x30
 * "BhvNode" and +0x28 "loopMode". */
class Object016bd6d8 : public Object016b9108 /* derived name */
{
  public:
    Object016bd6d8(const Name &name);
    virtual ~Object016bd6d8();

  private:
    int unknown24; /* +0x24: 2 from the constructor; not traced */
    int loopMode;  /* +0x28: zero from the constructor */
    u8 unknown2c[0x4];
    AtomicRef0045c470<Object016b9108> held30; /* +0x30: registered "BhvNode" */
};

/* derived name: the constructor (FUN_00e0e070): the base built from the
 * name, the reference empty; then the body: 2 at +0x24, the reference
 * emptied by an exchange (its first attempt peeled: the null just stored),
 * the loop mode cleared */
Object016bd6d8::Object016bd6d8(const Name &name) : Object016b9108(name), held30()
{
    unknown24 = 2;
    held30.clear();
    loopMode = 0;
}

Object016bd6d8::~Object016bd6d8()
{
    held30.clear();
}
