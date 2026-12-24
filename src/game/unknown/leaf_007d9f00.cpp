/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_clamp.h"
#include "tlg_game_creation.h"
#include "tlg_game_decalgroups.h"
#include "tlg_game_decalpulseredhot.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ae020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object00c29c00.h"
#include "tlg_game_object016bda38.h"
#include "tlg_game_quaternion.h"
#include "tlg_lua_bindings.h"
#include "tlg_game_rotationproduct.h"

/* apart from the creator FUN_007d9220 (inferred): the turn's constructor brings
 * the vectors of tlg_game_vector.h, whose initialiser that file does not have
 * (the creator holds coolColorDefault as an immediate, 0x7d93a0) */

/* derived name: the object a name stands for, found or made through the
 * record at +0x38 of the object at 0x5938c40 (func_00805360.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);
void FUN_0134b900(Quaternion *out, float degrees);           /* derived name; leaf_0134b900.cpp */
void FUN_0134ab60(Float4A *angles, const Float4A *rotation); /* derived name */

/* the group's frame: the material found by its name the first time (the
 * frame does nothing without it); the decals emptied when flag bit 0 asks;
 * then, under the decals' lock, the decals last first: each live redhot's
 * alpha and level moved by the frame's time over the four times (heating
 * while its heat lasts, cooling after; the alpha full ends the heating), its
 * heat spent, its colour the cool colour's lerp to the hot by its level with
 * the alpha byte scaled by its alpha, its emissive intensity and alpha
 * threshold from its level, flags 2, 8, 0x100 and 0x200 set; a redhot with
 * an anchor placed at the anchor's point on its node and turned to the
 * node's normal there and the anchor's angle; a redhot whose alpha is spent
 * marked spent (3) and, past the index at +0x290, removed */
// NONMATCHING: 2633 bytes for 2559 (round 2016C, two minis): the lock, the material, the steps and
// the state machine's clamps are the base's in kind. Left, in the function's order: (1) GVN's PRE
// gives the heat and level addresses a phi at the states' join (only alpha's in the base:
// 0x7da244/0x7da368/0x7da396 `lea rax, [r14+0x9c]` spilled to -0xd8); (2) the cooling alpha's
// branch laid out multiply-first (the base falls through to the division, 0x7da334); (3) the
// colour: the base packs the bytes into one 32-bit word (shl 0x10/8/0x18, cmovb on each shifted
// byte, 0x7da525 to 0x7da5a9), takes red and green back by shifts and converts the four lanes as
// one vector (vpinsrd, vpand, vcvtdq2ps, 0x7da5b6 to 0x7da5fd), blue direct; here the unit's
// InstCombine folds every extract to its byte (unit IR r2016: uitofp of each fptoui, the low
// clamps float selects); (4) the node's two point transforms' sum order. Lead for (3): an access
// to the colour's first four bytes as one partition (SROA integer widening of [0,4) with the a
// byte's store) so the extracts are made after the last scalar InstCombine.
void Object016ae020::update(float time)
{
    if (!MaterialDefinition.get()) {
        Object016b9108 *found = 0;
        FUN_00d44120(D_5938c40->unknown38, &found, Name("game/materials/SM_decal_redhot", false),
                     0);
        MaterialDefinition.set(found);
        if (!MaterialDefinition.get())
            return;
    }
    if (flags & 1) {
        Decal.clear();
        unknown290 = -1;
        flags &= ~1u;
    }
    Decal.lock.lock();
    for (int i = int(Decal.size()) - 1; i >= 0; --i) {
        DecalPulseRedhot *redhot =
            Decal.size() > unsigned(i) ? static_cast<DecalPulseRedhot *>(Decal.at(i)) : 0;
        bool alive = false;
        if (redhot->state != 3) {
            const float heatingColorStep = time / heatingColorTime;
            const float coolingColorStep = time / coolingColorTime;
            const float heatingAlphaStep = time / heatingAlphaTime;
            if (redhot->state == 0) {
                redhot->alpha = clampTo(redhot->alpha + heatingAlphaStep, 0.0f, 1.0f);
                const float heat = redhot->heat;
                redhot->level = clampTo(
                    redhot->level + (heat > 0.0f ? heat * heatingColorStep : -coolingColorStep),
                    0.0f, 1.0f);
                if (redhot->alpha >= 1.0f)
                    redhot->state = 1;
            } else if (redhot->state == 1) {
                const float heat = redhot->heat;
                redhot->alpha = clampTo(redhot->alpha + (heat > 0.0f ? heat * heatingAlphaStep
                                                                     : -(time / coolingAlphaTime)),
                                        0.0f, 1.0f);
                redhot->level = clampTo(
                    redhot->level + (heat > 0.0f ? heat * heatingColorStep : -coolingColorStep),
                    0.0f, 1.0f);
            }
            redhot->heat = 0.0f;
            Color00c8abb0 colour = lerp(coolColor, hotColor, clamp(redhot->level, 0.0f, 1.0f));
            colour.a = u8(colour.a * clamp(redhot->alpha, 0.0f, 1.0f));
            redhot->color = Color016b8450(colour);
            redhot->flags |= 0xa;
            redhot->emissiveIntensity = clamp(redhot->level, 0.0f, 1.0f) * emissive;
            redhot->alphathreshold = 0.8f - redhot->level * 0.75f;
            redhot->flags |= 0x300;
            if (redhot->anchor) {
                const Object016b85e0 *node = redhot->anchor->node.get();
                const Float4A &point = redhot->anchor->position;
                const float x = node->localMatrix.rows[0].x * point.x +
                                node->localMatrix.rows[1].x * point.y +
                                node->localMatrix.rows[2].x * point.z + node->localMatrix.rows[3].x;
                const float y = node->localMatrix.rows[0].y * point.x +
                                node->localMatrix.rows[1].y * point.y +
                                node->localMatrix.rows[2].y * point.z + node->localMatrix.rows[3].y;
                const float z = node->localMatrix.rows[0].z * point.x +
                                node->localMatrix.rows[1].z * point.y +
                                node->localMatrix.rows[2].z * point.z + node->localMatrix.rows[3].z;
                const Float4A &normal = redhot->anchor->normal;
                const float nx = node->localMatrix.rows[0].x * normal.x +
                                 node->localMatrix.rows[1].x * normal.y +
                                 node->localMatrix.rows[2].x * normal.z +
                                 node->localMatrix.rows[3].x;
                const float ny = node->localMatrix.rows[0].y * normal.x +
                                 node->localMatrix.rows[1].y * normal.y +
                                 node->localMatrix.rows[2].y * normal.z +
                                 node->localMatrix.rows[3].y;
                const float nz = node->localMatrix.rows[0].z * normal.x +
                                 node->localMatrix.rows[1].z * normal.y +
                                 node->localMatrix.rows[2].z * normal.z +
                                 node->localMatrix.rows[3].z;
                redhot->position.x = x;
                redhot->position.y = y;
                redhot->position.z = z;
                const Object0020d4b0 arc(Float4A(0.0f, 1.0f, 0.0f, 0.0f),
                                         Float4A(nx, ny, nz, 0.0f));
                const Quaternion turn(rotationY(redhot->anchor->angle).xyzw);
                Quaternion rotation;
                FUN_013439c0(&rotation.xyzw, &arc.rotation.xyzw, &turn.xyzw);
                Float4A angles;
                FUN_0134ab60(&angles, &rotation.xyzw);
                redhot->rotation = Float3Data{angles.x, angles.y, angles.z};
            }
            alive = redhot->alpha > 0.0f;
            if (!alive)
                redhot->state = 3;
        }
        if (!alive) {
            if (unknown290 == i)
                unknown290 = -1;
            if (unknown290 < i)
                removeDecal(i);
        }
    }
    Decal.lock.unlock();
}
