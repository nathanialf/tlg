/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16b7e18
 * (config/vtables.derived.base.txt), over Object01343880 (slots 5, 6 and 8
 * its, slot 7 overridden here), Base016d2068 (tlg_game_base016cbbf8.h) its
 * second base at +0x38 (cleared before the vptr is stored). 0x70 bytes; the
 * type registration names its fields from +0x48 ("CurveData", "target",
 * "property", "weight", "flags", "command", "time", "tag"). Its constructor
 * FUN_00bff9d0 (below) clears +0x48 to +0x58, stores 1.0 at +0x5c, 5 at
 * +0x60 and zero to +0x6c, then hands a reference to the object to
 * FUN_00bed900. Slot 7 is the class's first virtual not defined in the
 * class, so this unit emits the vtable and with it the inline destructor:
 * its complete destructor 0x13a1bc0 a jump to the base-object one 0x13a1bf0
 * (D45), its deleting destructor 0x13a1bd0. */
class Object016b7e18 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    Object016b7e18(const Name &name);

    /* the base-object destructor FUN_013a1bf0: the body is empty; the names
     * at +0x6c and +0x58 and the references at +0x50 and +0x48 are released
     * in that order, then the base's members (Object016b9108's names at
     * +0x10 and +0xc) */
    virtual ~Object016b7e18() {}

    /* slot 7, FUN_00bffb00: named as the base's slot is (an override carries
     * the base's name) */
    virtual void FUN_001af750();

  private:
    Ref00503fb0<Object016b9108> curveData48; /* +0x48: registered "CurveData" */
    Ref00503fb0<Object016b9108> target50;    /* +0x50: registered "target" */
    Name property58;                         /* +0x58: registered "property" */
    float weight5c; /* +0x5c: registered "weight"; 1.0 from the constructor */
    int flags60;    /* +0x60: registered "flags"; 5 from the constructor, bit 0 tested by slot 7 */
    int command64;  /* +0x64: registered "command"; set to 1 by slot 7 */
    float time68;   /* +0x68: registered "time" */
    Name tag6c;     /* +0x6c: registered "tag" */
};

/* derived names: the object at 0x5938c40 holds at +0xb8 the list the
 * constructor below adds its object to (FUN_00bed900) */
struct List00bed900; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb8];
    List00bed900 *unknownb8; /* +0xb8 */
};

extern Object05938c40 *D_5938c40;

/* derived name: adds a counted reference to the list, as FUN_00ce22e0
 * (leaf_00ce22e0.cpp); the reference is passed by value (a temporary at
 * [rbp-0x28]) */
void FUN_00bed900(List00bed900 *list, AtomicRef0045c470<Object016b9108> object);

/* derived name: the constructor (FUN_00bff9d0): the bases built from the
 * name, the members set, then the object adds a reference to itself to the
 * list the object at 0x5938c40 holds at +0xb8 (Object016d1e20's shape,
 * leaf_00ceae70.cpp). Its creator FUN_00bfe140 calls it. */
// NONMATCHING: FUN_00bff9d0: the base splits the call at the null test of `this` (the reference handed to FUN_00bed900 stays known after the call, so its release folds to `this`), as Object016d1e20's constructor does only in the whole module, where its callee FUN_00ce22e0 is defined; FUN_00bed900 is a creation-lock list add (D88 class) not in the module. Lead (not compiled): the callee's definition (FunctionAttrs on the by-value reference).
Object016b7e18::Object016b7e18(const Name &name)
    : Object01343880(name), curveData48(), target50(), property58(), weight5c(1.0f), flags60(5),
      command64(0), time68(0.0f), tag6c()
{
    FUN_00bed900(D_5938c40->unknownb8, AtomicRef0045c470<Object016b9108>(this));
}

/* derived names: slot 7 of the vtable at 0x16b7e18 (its pointer at
 * 0x16b7e60): sets the command at +0x64 to 1 when bit 0 of the flags at
 * +0x60 is set (`testb $1`) */
void Object016b7e18::FUN_001af750()
{
    if (flags60 & 1)
        command64 = 1;
}
