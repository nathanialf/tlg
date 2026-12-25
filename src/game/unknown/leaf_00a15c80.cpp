/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_attachingprojectileext.h"
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b1bf0.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ce150.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_hks.h"

extern const Type00503fb0 *D_5823930; /* derived name: the component's type */
extern Type00503fb0 *D_5948f08;       /* derived name: a shape component's type */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */

/* derived names: the object the pointer at 0x57c9390 holds: the physics at
 * +0x58 and the save record at +0x108
 * (tlg_game_object016b1c18.h), whose game progress holds the condor's
 * state */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x58];
    Object016b1bf0 *unknown58; /* +0x58 */
    u8 unknown60[0xa8];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c8c990(ArgumentReader00c8c290 *reader, s64 *value);              /* derived name */

/* derived names: the script C function "PhysicsCondorStateRestoreSpearInfo"
 * (registered by FUN_00c87e30): with exactly three arguments, two nodes and
 * a spear info's index (not negative), the first node's projectile
 * component and the second's shape component are paired in a record with
 * the spear info's first three words; the projectile's node is handed to
 * FUN_00c59ef0 under the world's reader lock, the spear info takes the
 * projectile's name's index as its id, the projectile's flag 0x200 is set
 * and the record appended (FUN_009fa810); returns 0 */
// NONMATCHING: 911 of 923 bytes, 104 of 205 instructions. The calls, the walks and the record's
// stores are the base's in kind and order. Left: (1) registers from 0xa15d85 on: the base keeps the
// projectile in r15 to the end and spills the first count's address, the condor and the node to
// bring up to date; the build spills the projectile and the condor; (2) 0xa15f11: the base clears
// the record's pair whole, the build its first half; (3) 0xa15e69 to 0xa15e81: FUN_00a156b0's order
int FUN_00a15c80(lua_State *state) /* derived name */
{
    if (argumentCount(state) != 3)
        return 0;
    Object016b9108 *first = 0;
    Object016b9108 *second = 0;
    s64 index = -1;
    ArgumentReader00c8c290 firstReader(state);
    FUN_00c8c290(&firstReader, &first);
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    ArgumentReader00c8c290 indexReader(state, 2);
    FUN_00c8c990(&indexReader, &index);
    /* each value kept past the walks once tested (the index's copy at
     * rbp-0xd0, 0xa15df9) */
    Object016b9108 *projectileNode = first; /* derived name */
    if (!projectileNode || !projectileNode->isKindOf(D_5939080))
        return 0;
    Object016b9108 *shapeNode = second; /* derived name */
    if (!shapeNode || !shapeNode->isKindOf(D_5939080))
        return 0;
    const s64 spear = index; /* derived name */
    if (spear < 0)
        return 0;
    AttachingProjectileExt *projectile = static_cast<AttachingProjectileExt *>(
        static_cast<Object016b85e0 *>(projectileNode)->findComponent(D_5823930));
    Object01343880 *shape = static_cast<Object016b85e0 *>(shapeNode)->findComponent(D_5948f08);
    if (!projectile || !shape)
        return 0;
    Object016ce150 *condor = D_57c9390->unknown108->GameProgress.get()->CondorState.get();
    const SpearInfo016ce150 &info = condor->spearInfo.at(spear);
    Record009fa810 record;
    record.pair.first = projectile;
    record.pair.second = shape;
    record.point = info.point;
    record.triangle = info.triangle;
    record.unknown1c = 0;
    updateTransform(projectile->node);
    condor->FUN_00a16960(info.id, projectile->name.index);
    projectile->flags34 |= 0x200;
    FUN_009fa810(D_57c9390->unknown58->held18.get(), record);
    return 0;
}
