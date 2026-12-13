/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00830e50.cpp, leaf_00830fa0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00830e50(void *, const Name &name);
void FUN_00830fa0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of BrainControlExt */
extern Type00503fb0 *D_581c8a0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d7708 (guard 0x57d7700), 0x581c990 (guard 0x581c988), 0x581b0a8 (guard 0x581b0a0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &soldierSpellBulletConfigName() /* derived name */
{
    static Name D_57d7708("SoldierSpellBulletConfig", false);
    return D_57d7708;
}

inline const Name &brainControlExtName() /* derived name */
{
    static Name D_581c990("BrainControlExt", false);
    return D_581c990;
}

inline const Name &timerExtName() /* derived name */
{
    static Name D_581b0a8("TimerExt", false);
    return D_581b0a8;
}

/* derived names: the named values of "darkDomeStatus", "darkDomeMode", "attackPhase": guarded static tables (0x581c8b0, guard 0x581c8a8, vtable 0x16c7498; 0x581c918, guard 0x581c910, vtable 0x16c73f0; 0x581c950, guard 0x581c948, vtable 0x16c73a8; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7498 &darkDomeStatusNames() /* derived name */
{
    static Object016c7498 D_581c8b0;
    return D_581c8b0;
}

inline Object016c73f0 &darkDomeModeNames() /* derived name */
{
    static Object016c73f0 D_581c918;
    return D_581c918;
}

inline Object016c73a8 &attackPhaseNames() /* derived name */
{
    static Object016c73a8 D_581c950;
    return D_581c950;
}

/* derived names: the registration of the class "BrainControlExt" under "TimerExt" (0x280 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "counter" at +0x38 (kind 0x4, flags 0x202); "args" at +0x40 (kind 0xc, flags 0x202);
 * "hitWaveNear" at +0x70 (kind 0x4); "hitWaveFar" at +0x74 (kind 0x4); "hitWaveSpeed" at +0x78
 * (kind 0x4); "hitWaveScale" at +0x7c (kind 0x4); "damageMax" at +0x98 (kind 0x4); "damageMin" at
 * +0x9c (kind 0x4); "damageRate" at +0xa0 (kind 0x4, flags 0x3); "spikeExp" at +0xa4 (kind 0x4);
 * "spikeWave" at +0xa8 (kind 0x5); "spikeScroll" at +0xb0 (kind 0x5); "pointLo" at +0xc0 (kind
 * 0x4); "pointHi" at +0xc4 (kind 0x4); "pointExp" at +0xc8 (kind 0x4); "pointAmount" at +0xb8 (kind
 * 0x4); "pointSpeed" at +0xbc (kind 0x4); "pointRate" at +0xe0 (kind 0x4, flags 0x3);
 * "blobInterval" at +0xe8 (kind 0x4); "blobRate" at +0xec (kind 0x4, flags 0x3); "blobApply" at
 * +0xf0 (kind 0x4); "specDir" at +0x100 (kind 0x7); "specExp" at +0x110 (kind 0x4); "rimExp" at
 * +0x114 (kind 0x4); "darkDomeSize" at +0x130 (kind 0x5); "darkDomeWarnSize" at +0x138 (kind 0x4);
 * "darkDomeAttackSize" at +0x13c (kind 0x4); "darkDomeTriggerStopTime" at +0x140 (kind 0x4);
 * "darkDomeHealFastSpeed" at +0x144 (kind 0x4); "darkDomeHealSlowSpeed" at +0x148 (kind 0x4);
 * "darkDomeDamageSpeed" at +0x14c (kind 0x4); "darkDomeIdlingSpeed" at +0x150 (kind 0x4);
 * "darkDomeRotSpeed" at +0x164 (kind 0x4); "darkDomeScale" at +0x158 (kind 0x4, flags 0x3);
 * "darkDomeStatus" at +0x168 (kind 0x0, flags 0x2, on the table darkDomeStatusNames);
 * "darkDomeMode" at +0x16c (kind 0x0, flags 0x2, on the table darkDomeModeNames);
 * "darkDomeTransMin" at +0x170 (kind 0x4); "darkDomeTransMax" at +0x174 (kind 0x4);
 * "darkDomeTransExp" at +0x178 (kind 0x4); "attackPhase" at +0x17c (kind 0x0, flags 0x2, on the
 * table attackPhaseNames); "attackOutVelo" at +0x188 (kind 0x4); "needlerFirstAttack" at +0x1bc
 * (kind 0x1); "needlerFirstMax" at +0x1c0 (kind 0x1); "needlerHzAttack" at +0x1cc (kind 0x4);
 * "needlerConfigAttack" at +0x1d8 (kind 0xc); "needlerHzBreak" at +0x1d0 (kind 0x4);
 * "needlerConfigBreak" at +0x1e0 (kind 0xc); "brainCoreRot" at +0x218 (kind 0x4, flags 0x2);
 * "brainCoreRotSpeed" at +0x21c (kind 0x4); "brainCoreScale" at +0x220 (kind 0x4, flags 0x2);
 * "brainCoreDieScale" at +0x224 (kind 0x5); "brainCoreDieSpeed" at +0x22c (kind 0x5);
 * "brainCoreDieEpsilon" at +0x234 (kind 0x4); "brainCoreEndTime" at +0x23c (kind 0x4);
 * "brainCoreTriggerLight" at +0x244 (kind 0x4); "brainCoreBlink" at +0x248 (kind 0x4);
 * "brainCoreBlinkHz" at +0x250 (kind 0x4); "brainCoreBlinkMinMax" at +0x254 (kind 0x5); then the
 * registry's entry (0x837214) */
// NONMATCHING: module only: 5235/5238 in the wide mini with leaf_00d0c810.cpp,
// leaf_0134c7d0.cpp, leaf_0134b170.cpp and leaf_0134ae30.cpp, 25602 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00830fb0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581c8a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x202, Name("counter", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x202, Name("args", false), D_5949950[0], 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("hitWaveNear", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("hitWaveFar", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("hitWaveSpeed", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("hitWaveScale", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("damageMax", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("damageMin", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x3, Name("damageRate", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("spikeExp", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x5, 0x0, Name("spikeWave", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x5, 0x0, Name("spikeScroll", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointLo", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointHi", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointExp", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointAmount", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointSpeed", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x4, 0x3, Name("pointRate", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("blobInterval", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x4, 0x3, Name("blobRate", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x4, 0x0, Name("blobApply", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x7, 0x0, Name("specDir", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("specExp", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("rimExp", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x5, 0x0, Name("darkDomeSize", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeWarnSize", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeAttackSize", false), noTypeName(), 0x13c);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeTriggerStopTime", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeHealFastSpeed", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeHealSlowSpeed", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeDamageSpeed", false), noTypeName(), 0x14c);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeIdlingSpeed", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeRotSpeed", false), noTypeName(), 0x164);
        fields.push(field);
        field.set(0x4, 0x3, Name("darkDomeScale", false), noTypeName(), 0x158);
        fields.push(field);
        Object016c7498 &darkDomeStatusTable = darkDomeStatusNames();
        if (darkDomeStatusTable.size() == 0) {
            darkDomeStatusTable.add(Name("Normal"), 0);
            darkDomeStatusTable.add(Name("Sleep"), 1);
            darkDomeStatusTable.add(Name("IdlingHold"), 2);
            darkDomeStatusTable.add(Name("Idling"), 3);
            darkDomeStatusTable.add(Name("Decline"), 4);
            darkDomeStatusTable.add(Name("DieBefore"), 5);
            darkDomeStatusTable.add(Name("Die"), 6);
            darkDomeStatusTable.add(Name("Dead"), 7);
            darkDomeStatusTable.add(Name("Break"), 8);
        }
        field.setNamed(0x0, 0x2, &darkDomeStatusTable, Name("darkDomeStatus", false), 0x168);
        fields.push(field);
        Object016c73f0 &darkDomeModeTable = darkDomeModeNames();
        if (darkDomeModeTable.size() == 0) {
            darkDomeModeTable.add(Name("Normal"), 0);
            darkDomeModeTable.add(Name("Warning"), 1);
            darkDomeModeTable.add(Name("Attack"), 2);
        }
        field.setNamed(0x0, 0x2, &darkDomeModeTable, Name("darkDomeMode", false), 0x16c);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeTransMin", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeTransMax", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x4, 0x0, Name("darkDomeTransExp", false), noTypeName(), 0x178);
        fields.push(field);
        Object016c73a8 &attackPhaseTable = attackPhaseNames();
        if (attackPhaseTable.size() == 0) {
            attackPhaseTable.add(Name("Reset"), 0);
            attackPhaseTable.add(Name("Standby"), 1);
            attackPhaseTable.add(Name("Attack"), 2);
            attackPhaseTable.add(Name("Done"), 3);
        }
        field.setNamed(0x0, 0x2, &attackPhaseTable, Name("attackPhase", false), 0x17c);
        fields.push(field);
        field.set(0x4, 0x0, Name("attackOutVelo", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x1, 0x0, Name("needlerFirstAttack", false), noTypeName(), 0x1bc);
        fields.push(field);
        field.set(0x1, 0x0, Name("needlerFirstMax", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("needlerHzAttack", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0xc, 0x0, Name("needlerConfigAttack", false), soldierSpellBulletConfigName(),
                  0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("needlerHzBreak", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0xc, 0x0, Name("needlerConfigBreak", false), soldierSpellBulletConfigName(),
                  0x1e0);
        fields.push(field);
        field.set(0x4, 0x2, Name("brainCoreRot", false), noTypeName(), 0x218);
        fields.push(field);
        field.set(0x4, 0x0, Name("brainCoreRotSpeed", false), noTypeName(), 0x21c);
        fields.push(field);
        field.set(0x4, 0x2, Name("brainCoreScale", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x5, 0x0, Name("brainCoreDieScale", false), noTypeName(), 0x224);
        fields.push(field);
        field.set(0x5, 0x0, Name("brainCoreDieSpeed", false), noTypeName(), 0x22c);
        fields.push(field);
        field.set(0x4, 0x0, Name("brainCoreDieEpsilon", false), noTypeName(), 0x234);
        fields.push(field);
        field.set(0x4, 0x0, Name("brainCoreEndTime", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0x4, 0x0, Name("brainCoreTriggerLight", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x0, Name("brainCoreBlink", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("brainCoreBlinkHz", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x5, 0x0, Name("brainCoreBlinkMinMax", false), noTypeName(), 0x254);
        fields.push(field);
        fields.lock.unlock();
        D_581c8a0 = FUN_00cbb0e0(D_5945a38, brainControlExtName(), timerExtName().index, 0x280,
                                 &fields, 0x100, FUN_00830e50, FUN_00830fa0, 0, 0);
    }
    D_16dc090 = saved;
}
