/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_member01367690.h"
#include "tlg_game_name.h"
#include "tlg_game_object0136a700.h"
#include "tlg_game_record01361d60.h"
#include "tlg_game_slot013672d0.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_006dbd70 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca367[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5814dc0(D_15cb5dd, false);
Name D_5814dc4(D_15cb5e6, false);
Name D_5814cb0(D_15ca367, false);

/* derived name: FUN_013618c0, the member reset in field order: the
 * vectors set to VECTOR_W, the Names released (each only when set:
 * `test rax, rax; je` over the release and the clear), the reference
 * emptied by compare-and-swap and dropped */
void Member01367690::reset()
{
    unknown0 = VECTOR_W;
    unknown10 = VECTOR_W;
    unknown20 = VECTOR_W;
    unknown30 = VECTOR_W;
    unknown40 = VECTOR_W;
    unknown50 = 0;
    unknown58 = -1;
    name5c.release();
    unknown60 = 0.0f;
    for (int i = 0; i < 6; ++i)
        unknown64[i] = FLT_MAX;
    unknown7c = 0.0f;
    unknown80 = VECTOR_W;
    name90.release();
    unknown94 = FLT_MAX;
    unknown98 = 0;
    referencea0.clear();
    unknowna8 = 0;
    unknownb0 = 0;
    unknownb8 = 0;
}

/* derived name: FUN_01361760, the reset of one of Object013672d0's seven
 * records (tlg_game_slot013672d0.h), in field order: the vectors set to
 * VECTOR_W, the plain fields, the name released, then the floats */
void Slot013672d0::FUN_01361760()
{
    unknown0 = VECTOR_W;
    unknown10 = VECTOR_W;
    unknown20 = VECTOR_W;
    unknown30 = 0;
    for (int i = 0; i < 4; ++i)
        unknown34[i] = FLT_MAX;
    unknown44 = 0.0f;
    unknown48 = -1;
    unknown50 = 0;
    unknown58 = Float4(1.0f, 0.0f, 0.0f, 0.0f);
    name68.release();
    unknown6c = FLT_MAX;
    unknown70 = 0;
    unknown74 = 0;
    unknown78 = FLT_MAX;
    unknown7c = 0;
    unknown80 = 0;
    unknown84 = FLT_MAX;
    unknown88 = FLT_MAX;
    for (int i = 0; i < 4; ++i)
        unknown8c[i] = 0.0f;
    unknown9c = FLT_MAX;
    unknowna0 = FLT_MAX;
    for (int i = 0; i < 4; ++i)
        unknowna4[i] = 0.0f;
    unknownb4 = 0;
}

/* derived name: the record emptied, its points this file's VECTOR_W and its
 * pairs set */
void Record01364660::reset()
{
    unknown0 = 0;
    unknown8 = 0;
    unknown10 = 0;
    point20 = VECTOR_W;
    point30 = VECTOR_W;
    point40 = VECTOR_W;
    unknown50 = 0;
    held58.clear();
    name60.release();
    pair64 = Pair01364660(-1, -1);
    unknown90 = 0;
    unknown6c = -1;
    unknown70 = 0;
    point80 = VECTOR_W;
    pair94 = Pair01364660(0, -1);
    unknown9c = 0;
    unknowna0 = 0;
}

/* derived name: the record emptied, its points this file's VECTOR_W and its
 * distances the largest float */
void Record01361d60::reset()
{
    unknown0 = 0;
    held8.clear();
    held10.clear();
    held18.clear();
    point20 = VECTOR_W;
    pair30.set(FLT_MAX, 0.0f);
    point40 = VECTOR_W;
    for (int i = 0; i < 4; ++i)
        extent50[i] = FLT_MAX;
    distance60 = FLT_MAX;
    distance64 = 0.0f;
    unknown68 = 0;
    distance6c = FLT_MAX;
    distance70 = 0.0f;
    point80 = VECTOR_W;
    point90 = VECTOR_W;
    pointa0 = VECTOR_W;
    pointb0 = VECTOR_W;
    pointc0 = VECTOR_W;
    distanced0 = FLT_MAX;
    unknown104 = 0;
    unknown10c = 0;
    for (int i = 0; i < 8; ++i)
        unknownd4[i] = 0.0f;
    name108.release();
    held110.clear();
    distance118 = FLT_MAX;
    indices11c = Indices01361d60(0, -1);
}
