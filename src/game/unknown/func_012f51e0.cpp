/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_names01496780.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016c3600.h"
#include "tlg_game_object016d7eb0.h"
#include "tlg_game_fade013d2490.h"

/* derived names: FUN_012f51e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), two names, the list below, a name from
 * "Player", an empty one and a vector (0, -9.8, 0): gravity. The list: the
 * joints of the four feet (front left and right, hind left and right), each
 * a record of the foot's base and its middle, index and ring finger joints;
 * the list is destroyed by the array destructor the compiler writes for it,
 * FUN_012f58a0, which reaches it by a direct operand (file-local, D17).
 * What reads the list is not traced. */
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ada5f0(D_15cb5dd, false);
Name D_5ada5f4(D_15cb5e6, false);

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

extern const char D_15cb414[7];

Name D_5ada4f0(D_15cb414, false);
Name D_5ada4b0;
Vector4 D_5ada510(0.0f, -9.8f, 0.0f, 1.0f); /* derived name */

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

/* derived name: slot 4 of the vtable at 0x16d7e68, Object016d5668's slot 4
 * (FUN_01404660, func_0108cf60.cpp) over these fields: for each of the five
 * poses, the frame of its list of pairs and the vector of its list of
 * vectors at `frame` take the model's pose: its position and its rotation
 * turned to w not negative, then its vector at +0x20 */
void Object016d7e68::slot4(int frame)
{
    for (int i = 0; i < 5; ++i) {
        takePose(lists28.at(i).at(frame), *model, values10.at(i));
        listsa0.at(i).at(frame).floats() = model->pose(values10.at(i)).scale;
    }
}

/* derived name: the name the object is made under */
extern const char D_15caee6[23];

/* derived name: the complete constructor (called by the creator
 * FUN_012ec000): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the members, then the name set and the pointers after it cleared
 * (FUN_00f6f220's form) */
Object016c3600::Object016c3600(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown12c0(_mm_setzero_ps()),
      unknown12d0(_mm_setzero_ps())
{
    unknown1c4 = false;
    unknown1c8 = -1;
    unknown1cc = -1;
    active1d0 = 0;
    unknown1d4 = 0;
    name1c0 = Name(D_15caee6, false);
    registry = 0;
    unknown1f0 = 0;
    unknown1f8 = 0;
}
