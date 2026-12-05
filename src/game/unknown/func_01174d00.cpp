/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016d4d28.h"

/* derived names: FUN_01174d00 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad4c60(D_15cb5dd, false);
Name D_5ad4c64(D_15cb5e6, false);

/* FUN_01446a80: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d6178::Object016d6178(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = _mm_setzero_ps();
        frames40[key].resetSecond();
    }
}

/* FUN_01446550 */
// NONMATCHING: 1309 bytes for the base's 1325 (60/270, round 698S; the vtable of Object01446550
// now merges with Object016d6130's, emitted here through its key function FUN_01448740, so the
// one address is formed once). The zero vectors' resize: the base looks the block's owner up
// with the tag-10 test (tlg_game_block.h's reallocateOwnedBlock, the open split of round 324E),
// this build without it. The four sets are written one by one: as a loop of four 3.7.1 keeps
// the loop (815 bytes), the base has four copies
Object01446550::Object01446550()
{
    sets170.resize(4);
    unknown160[0] = -1;
    sets170.at(0).frames.resize(3);
    unknown160[1] = -1;
    sets170.at(1).frames.resize(3);
    unknown160[2] = -1;
    sets170.at(2).frames.resize(3);
    unknown160[3] = -1;
    sets170.at(3).frames.resize(3);
}

/* derived name: slot 3 of the vtable at 0x16d6130 (FUN_01404480's shape,
 * func_0108cf60.cpp), the class's key function: the model kept at +0x8 and
 * the int at +0x9c, every frame set made `count` frames long with this file's
 * VECTOR_W (the body of FUN_013e5560 in line here), then each of the five
 * vector sets made `count` vectors long, zero, and every vector set to one */
void Object016d6130::FUN_01448740(FadeModel013d4610 *model, int value, unsigned count)
{
    this->model = model;
    unknown9c = value;
    for (unsigned i = 0; i < this->count; ++i)
        sets28.at(i).frames.resize(count);
    for (int i = 0; i < 5; ++i) {
        vectorSets.at(i).vectors.resize(count);
        for (unsigned k = 0; k < count; ++k)
            vectorSets.at(i).vectors.at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
    }
}
