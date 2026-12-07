/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_object016a7a50.h"

/* derived name: the constructor (FUN_00297190): its base Object016aed28 is
 * built from the name passed on (FUN_0083dcb0), the arrays and the name
 * empty; then the name at +0x598 set to "Ai2.Utils.StaticVolume._EnterEntity",
 * interned as a reference (`mov ecx, 1`), and the two registered ints after
 * it cleared (one 8-byte store) */
Object016a7a50::Object016a7a50(const Name &name) : Object016aed28(name)
{
    name598 = Name("Ai2.Utils.StaticVolume._EnterEntity", true);
    charaType = 0;
    overlapSelectRule = 0;
}

/* derived names: the complete destructor FUN_00297320 of the class at
 * 0x16a7a50: the body is empty; the arrays of names at +0x5c0 and +0x5a8,
 * the name at +0x598 and the array at +0x580 are torn down, then the base's
 * destructor 0x83df00 runs as a tail call. FUN_00297570, slot 1, is the
 * deleting one. */
Object016a7a50::~Object016a7a50() {}

/* derived names: the names the filters are read against: the component's
 * name looked up (0x57cae24), the kind that stands for another (0x57cae28)
 * and the one it stands for (0x57cae2c), this file's (func_00297880.cpp);
 * the two kinds a target without an exclusive filter must be (0x582d090,
 * 0x582d094, func_00ad6110.cpp's) */
extern Name D_57cae24;
extern Name D_57cae28;
extern Name D_57cae2c;
extern Name D_582d090;
extern Name D_582d094;

/* derived name: whether a kind is one of the two a target without an
 * exclusive filter must be (the name taken by value) */
static inline bool isTargetKind(Name kind)
{
    return kind == D_582d090 || kind == D_582d094;
}

/* derived names: FUN_00297590: the target's name added to the targets
 * (once) when its component named 0x57cae24 passes the filters: with an
 * exclusive filter the component's kind must be in it (or be 0x57cae28
 * with 0x57cae2c in it); without one the kind must be a target kind and,
 * with an exclude filter, not in it (nor be 0x57cae28 with 0x57cae2c in the
 * exclusive filter). Both counts are read before the lookup. */
// NONMATCHING: 736 of 748 bytes in a mini with leaf_01344a20.cpp (the append in line; 2
// compiles; there the append's row has no other caller and goes): the target-kind test's two compares
// are set before the name copy's release here and kept as bytes, where the base keeps the two
// names' indices and compares after the release (`setne; setne; and` at 0x29766c); the exclude
// search's loop and the blocks' order follow from it. Next: the IR of the else arm before
// CodeGenPrepare (whether the compares reach it in the release's predecessor block).
void FUN_00297590(Object016a7a50 *sensor, Object016b9108 *target)
{
    if (!target)
        return;
    const unsigned excludes = sensor->names5a8.size();
    const unsigned exclusives = sensor->names5c0.size();
    Component00503fb0 *component =
        FUN_002a45c0(static_cast<Object016b85e0 *>(target), &D_57cae24, 1);
    if (!component)
        return;
    bool add;
    if (exclusives) {
        add = sensor->names5c0.indexOf(component->name58) >= 0 ||
              (component->name58 == D_57cae28 && sensor->names5c0.indexOf(D_57cae2c) >= 0);
    } else {
        add = isTargetKind(component->name58);
        if (add && excludes)
            add = !(sensor->names5a8.indexOf(component->name58) >= 0 ||
                    (component->name58 == D_57cae28 && sensor->names5c0.indexOf(D_57cae2c) >= 0));
    }
    if (add && !sensor->names580.contains(target->name))
        sensor->names580.add(target->name);
}
