/* src/include/tlg_game_object016b9a90.h: a fixed list of 4 names with an int
 * each, the class of the enumeration table at 0x5946a60 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9A90_H
#define TLG_GAME_OBJECT016B9A90_H

#include "tlg_game_name.h"
#include "tlg_game_object016c73a8.h"

/* derived names: the class whose vtable is at 0x16b9a90
 * (config/vtables.derived.base.txt, stored by FUN_00cf5710 into the static
 * 0x5946a60 at 0xcf5868): Object016c73a8's list of 4 named values (the
 * object's +0x8 to +0x18 one 16-byte store {0, 4, 0, 0} from 0x15453a0 at
 * 0xcf5842, the other three names cleared at 0xcf584a to 0xcf585e, then
 * "Static" appended inline and "Dynamic", "Kinematic", "Ragdoll" through
 * slot 2), its own destructor defined empty out of line
 * (leaf_00cf5c20.cpp), so its vtable's slots 0 and 1 are the bodies at
 * 0xcf5c20 and 0xcf5c30 */
class Object016b9a90 : public Object016c73a8 /* derived name */
{
  public:
    /* the four motion types appended (FUN_00cf5710, the initializer of
     * leaf_00cf2ea0.cpp, holds it in line: the vtable stored at 0xcf5868,
     * the first name appended in line, the other three through slot 2; the
     * names read at 0x15b7f4a, 0x15b7f51, 0x15b63e4, 0x15b63ee) */
    Object016b9a90()
    {
        add(Name("Static"), 0);
        add(Name("Dynamic"), 1);
        add(Name("Kinematic"), 2);
        add(Name("Ragdoll"), 3);
    }

    virtual ~Object016b9a90();
};

/* the motion types' table, FUN_00cf5710's static (__cxa_atexit at 0xcf5ad3),
 * named by the fields of FUN_00cf2ea0 and FUN_00423720 */
extern Object016b9a90 D_5946a60;

#endif
