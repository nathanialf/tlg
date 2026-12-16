/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_attachingprojectileext.h"
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ce150.h"
#include "tlg_game_record009fa810.h"
#include "tlg_hks.h"

extern const Type00503fb0 *D_5823930; /* derived name: the component's type */
extern Type00503fb0 *D_5948f08;       /* derived name: a shape component's type */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */

/* derived names: the object the pointer at 0x57c9390 holds: the records'
 * holder at +0x58's +0x18 and the save record at +0x108
 * (tlg_game_object016b1c18.h), whose game progress holds the condor's
 * state */
struct Member057c9390_58 { /* derived name */
    u8 unknown0[0x18];
    Holder009fa810 *unknown18;
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x58];
    Member057c9390_58 *unknown58; /* +0x58 */
    u8 unknown60[0xa8];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c8c990(ArgumentReader00c8c290 *reader, s64 *value);              /* derived name */
void FUN_00c59ef0(Object016b85e0 *node);                                    /* derived name */

/* derived names: the script C function "PhysicsCondorStateRestoreSpearInfo"
 * (registered by FUN_00c87e30): with exactly three arguments, two nodes and
 * a spear info's index (not negative), the first node's projectile
 * component and the second's shape component are paired in a record with
 * the spear info's first three words; the projectile's node is handed to
 * FUN_00c59ef0 under the world's reader lock, the spear info takes the
 * projectile's name's index as its id, the projectile's flag 0x200 is set
 * and the record appended (FUN_009fa810); returns 0 */
// NONMATCHING: 900 bytes for 923 in a mini with func_00503fb0.cpp (round 1878S, four compiles; 117/205):
// the readers, the walks, both component searches through one count address (findComponent),
// the world's reader lock and the calls are the base's in kind and order. Left: (1) registers: the
// base keeps the first node in rbx and the second in r13 and spills the first search's count
// address (rbp-0xd8, `lock dec [rax]`), the build the reverse; (2) the record: the base clears
// the pair with one 16-byte store, then stores the pair, the spear info's +4, +8, +0 and the byte
// last (0xa15f11..0xa15f55); the build stores the byte first and the words in order (lead: the
// record's own constructor or a member copy of the info's words, not traced)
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
    Record009fa810 record;
    record.pair.first = projectile;
    record.pair.second = shape;
    const SpearInfo016ce150 &info = condor->spearInfo.at(spear);
    record.unknown10 = info.unknown0[0];
    record.unknown14 = info.unknown0[1];
    record.unknown18 = info.unknown0[2];
    Object016b85e0 *node = projectile->node;
    D_5938c40->world->lockRead();
    FUN_00c59ef0(node);
    D_5938c40->world->unlockRead();
    condor->FUN_00a16960(info.id, projectile->name.index);
    projectile->flags34 |= 0x200;
    FUN_009fa810(D_57c9390->unknown58->unknown18, record);
    return 0;
}
