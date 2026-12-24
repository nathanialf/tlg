/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_game_clamp.h"
#include "tlg_game_creation.h"
#include "tlg_game_decalgroups.h"
#include "tlg_game_decalpulseredhot.h"
#include "tlg_game_node.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ae020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object00c29c00.h"
#include "tlg_game_object016bda38.h"
#include "tlg_game_quaternion.h"
#include "tlg_lua_bindings.h"
#include "tlg_game_rotationproduct.h"

Object016ae020::~Object016ae020() {}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x58193a0]; mov [0x59458a8], rax` before the
 * constructor's call, 0x7d9310); registered as "DecalPulseRedhotGroup" */
extern Type059458a8 *D_58193a0;

/* derived name: the creator of Object016ae020, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x2d0 bytes
 * allocated, the creation lock taken, the type's record left, and the object
 * constructed in place (0xc55320 called, the rest inlined) */
Object016b85e0 *FUN_007d9220(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae020));
    D_59458a4.lock();
    D_59458a8 = D_58193a0;
    return new (memory) Object016ae020(name);
}

extern Type00503fb0 *D_5948b00; /* derived name: the type of a plain node */

/* derived name: the group of the red-hot pulses made under the decals' node, in line in
 * FUN_001bd010 (0x1dae68 to 0x1daef1); the type is read once the name is made */
static void createDecalPulseRedhotGroup(Object016b85e0 *parent)
{
    Object016b85e0 *group = static_cast<Object016b85e0 *>(
        D_5945a38->object(Name("_decal_pulse_redhot", false), D_58193a0));
    FUN_00c55dd0(group, parent, 0);
}

/* derived name: the decals' node made under the world and the three groups
 * under it, in line in FUN_001bd010 (0x1dadd4 to 0x1db003) */
void createDecalGroups()
{
    Object016b85e0 *groups =
        static_cast<Object016b85e0 *>(D_5945a38->object(Name("_decal_groups", false), D_5948b00));
    FUN_00c55dd0(groups, D_5938c40->world.get(), 0);
    createDecalPulseRedhotGroup(groups);
    createDecalFootPrintGroup(groups);
    createDecalParticleSpotGroup(groups);
}
