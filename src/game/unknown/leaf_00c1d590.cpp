/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b7f00.h"
#include "tlg_game_object016b8088.h"

/* derived names: the object of an entry found in the record and put in the
 * reference (leaf_00d43f90.cpp) */
int FUN_00d43f90(Member05938c40_38 *record, Ref00503fb0<Object016b9108> *reference,
                 const Name &entry, int mode);

/* derived names (tlg_game_object016b7f00.h): the behaviour a name names put
 * in `held`, and the object of the name with "_Assoc" behind it put in
 * `associated`. The named object is taken as it stands when there is one,
 * else asked of the resources; either way it is held only when its type is
 * the one at 0x5938140 or derives from it */
void FUN_00c1d590(const Name *name, AtomicRef0045c470<Object016b9108> *held,
                  Ref00503fb0<Object016b9108> *associated)
{
    char text[512];
    sprintf(text, "%s_Assoc", name->string());
    FUN_00d43f90(D_5938c40->unknown38, associated, Name(Name::intern(text)), 0);
    held->clear();
    if (name->index == 0)
        return;
    Ref00503fb0<Object016b9108> found(*name);
    if (found.get()) {
        if (found.get()->isKindOf(D_5938140))
            held->set(found.get());
    } else if (FUN_00d43f90(D_5938c40->unknown38, &found, *name, 0)) {
        if (found.get()->isKindOf(D_5938140))
            held->set(found.get());
    }
}
