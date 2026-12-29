/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_character00724ca0.h"
#include "tlg_game_cursorray.h"
#include "tlg_game_log.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ad480.h"
#include "tlg_game_object016b9e98.h"
#include "tlg_game_object016ba2c8.h"
#include "tlg_game_skintriangle0021d600.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5817c20; /* the registered type of DynamicsHang (leaf_0077c7f0.cpp) */

/* derived name: the triangle under the cursor among those the mesh section of the character's hang
 * dynamics found: its corners and the weights of its points are printed.
 * INFERRED: a body of its own, taken in line at its one call, as pickPenetrationHistory() is in
 * FUN_007d8880 (leaf_007d8880.cpp). The frame shows its locals as it does there: the two points
 * (0x7d80d4, 0x7d810d; there 0x7d8962, 0x7d8992) lie ahead of the object (0x7d7fab; there
 * 0x7d8898), which the script function sets before them. */
static void pickHangMeshSection(const Object016ac7c8 *character)
{
    Object00774560 *dynamics = character->dynamicsList.at(4).get();
    const Object016ad480 *hang =
        isA(dynamics, D_5817c20) ? static_cast<const Object016ad480 *>(dynamics) : 0;
    const Section013398d0 *section = hang->unknown1e8.get();

    const Object0021e350 &grid = section->grid;
    Float4A from;
    Float4A to;
    cursorRay(from, to);
    Hit0021f8b0 hit;
    grid.FUN_0021f8b0(&hit, &from, &to, -1);
    if (hit.triangle < 0)
        return;
    const Record00220c10 &triangle = grid.found().at(hit.triangle);
    for (int i = 0; i < 3; ++i) {
        FUN_00c831d0(0, "pos[%d]=%f %f %f\n", i, triangle.corners[i].x, triangle.corners[i].y,
                     triangle.corners[i].z);
    }
    SkinTriangle0021d600 skin;
    if (FUN_0021d600(&skin, static_cast<const Object016b9108 *>(triangle.unknown40),
                     triangle.mark.index)) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 8; ++j) {
                FUN_00c831d0(0, "weight[%d]=%d %f\n", i, skin.corners[i].bones[j],
                             skin.corners[i].weights[j]);
            }
        }
    }
}

/* the script C function "CharacterHangDynamicsHasMeshSectionResultPicker" (FUN_001bd010 registers
 * it): the character handed to it has its hang dynamics' mesh section tried under the cursor.
 * Returns 0. The C function's own name is unknown. */
int FUN_007d7f90(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !isA(object, D_5814e08))
        return 0;
    const Object016ac7c8 *character = castCharacter(object);
    pickHangMeshSection(character);
    return 0;
}
