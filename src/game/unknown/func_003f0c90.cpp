/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a94b8.h"
#include "tlg_game_vector.h"

/* derived names: FUN_003f0c90 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d2ea0(D_15cb5dd, false);
Name D_57d2ea4(D_15cb5e6, false);
Name D_57d2ea8(D_15c627c);
Name D_57d2eac(D_15c62a5);

/* PlayerAi2Action_PickUp's constructor (FUN_003eebc0): this file's VECTOR_W
 * (0x3ef268) places it here. The volumes the player takes an item in, then
 * the names the action asks for */
Object016a94b8::Object016a94b8(const Name &name) : Object016b9108(name)
{
    volumeNames.push(Name("ItemRideOnVolume"));
    volumeNames.push(Name("ItemPickupVolume"));
    name40 = Name("barrel");
    name44 = Name("BarrelStartStack");
    name48 = Name("BarrelEndStack");
    name4c = Name("B_item_move");
    name50 = Name("TROPHY_Move_with_Two_Barrels");
    name54 = Name("Condor");
    name58 = Name("MK_barrel_off_from_boy");
    condorMouthBoneName = Name("jt_MouthAttach");
    condorMouthOffsetBoneSpace = Float4A(VECTOR_W);
    name70 = Name("Player_Item_Toss");
    name74 = Name("jt_AttachA");
}
