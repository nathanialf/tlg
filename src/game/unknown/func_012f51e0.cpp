/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_names01496780.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016d7eb0.h"

/* derived names: FUN_012f51e0 is this file's static initializer (1713
 * bytes, not written yet beyond the list below). Among its objects, the
 * joints of the four feet (front left and right, hind left and right), each
 * a record of the foot's base and its middle, index and ring finger joints;
 * the list is destroyed by the array destructor the compiler writes for it,
 * FUN_012f58a0, which reaches it by a direct operand (file-local, D17).
 * What reads the list is not traced. */
// NONMATCHING: the initializer FUN_012f51e0 is not written beyond this list (round 850E)
static Names01496780 D_5ada440[] = {
    {Name("jt_FootBase_FL"), Name("jt_Fing_FL_Middle"), Name("jt_Fing_FL_Middle2"),
     Name("jt_Fing_FL_Index"), Name("jt_Fing_FL_Index2"), Name("jt_Fing_FL_Ring"),
     Name("jt_Fing_FL_Ring2")},
    {Name("jt_FootBase_FR"), Name("jt_Fing_FR_Middle"), Name("jt_Fing_FR_Middle2"),
     Name("jt_Fing_FR_Index"), Name("jt_Fing_FR_Index2"), Name("jt_Fing_FR_Ring"),
     Name("jt_Fing_FR_Ring2")},
    {Name("jt_FootBase_HL"), Name("jt_Fing_HL_Middle"), Name("jt_Fing_HL_Middle2"),
     Name("jt_Fing_HL_Index"), Name("jt_Fing_HL_Index2"), Name("jt_Fing_HL_Ring"),
     Name("jt_Fing_HL_Ring2")},
    {Name("jt_FootBase_HR"), Name("jt_Fing_HR_Middle"), Name("jt_Fing_HR_Middle2"),
     Name("jt_Fing_HR_Index"), Name("jt_Fing_HR_Index2"), Name("jt_Fing_HR_Ring"),
     Name("jt_Fing_HR_Ring2")},
};

/* derived name: slot 3 of the vtable at 0x16d7e68, Object016d6130's slot 3
 * (FUN_01448740, func_01174d00.cpp) over these fields: the model kept at
 * +0x8 and the int at +0x9c, every key's list of pairs made `count` pairs
 * long with this file's VECTOR_W, then each of the five lists of vectors
 * made `count` vectors long, zero, and every vector set to one */
void Object016d7e68::FUN_01496290(FadeModel013d4610 *model, int value, unsigned count)
{
    this->model = model;
    unknown9c = value;
    for (unsigned i = 0; i < this->count; ++i)
        lists28.at(i).resize(count);
    for (int i = 0; i < 5; ++i) {
        listsa0.at(i).resize(count);
        for (unsigned k = 0; k < count; ++k)
            listsa0.at(i).at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
    }
}
