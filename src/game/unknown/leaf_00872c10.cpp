/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00872a80.cpp, leaf_00872c00.cpp, leaf_00872910.cpp, leaf_00872a70.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00872a80(void *, const Name &name);
void FUN_00872c00(Object00cb65f0 *object);
Object016b9108 *FUN_00872910(void *, const Name &name);
void FUN_00872a70(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of GuideSystemTask, GuideUIParameters */
extern Type00503fb0 *D_581e3a0; /* derived name */
extern Type00503fb0 *D_581e398; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581e3c8 (guard 0x581e3c0),
 * 0x57c93b0 (guard 0x57c93a8), 0x581e3b8 (guard 0x581e3b0)), each registered with Name's destructor
 * 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &guideSystemTaskName() /* derived name */
{
    static Name D_581e3c8("GuideSystemTask", false);
    return D_581e3c8;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &guideUIParametersName() /* derived name */
{
    static Name D_581e3b8("GuideUIParameters", false);
    return D_581e3b8;
}

/* derived names: the registration of the class "GuideSystemTask" under "Task" (0x1b8 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "IsSkipJumpCheck" at +0x1b0 (kind 0x0); then the registry's entry (0x873019) */
/* derived names: the registration of the class "GuideUIParameters" under "Object" (0x68 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "PrimaryPositionX" at +0x24 (kind 0x4); "PrimaryPositionY" at +0x28 (kind 0x4);
 * "SecondaryPositionX" at +0x2c (kind 0x4); "SecondaryPositionY" at +0x30 (kind 0x4); "Frame_Width"
 * at +0x34 (kind 0x4); "Frame_Width_NoTitle" at +0x38 (kind 0x4); "Frame_Height" at +0x3c (kind
 * 0x4); "Frame_Title_OffsetX" at +0x40 (kind 0x4); "Frame_Title_OffsetY" at +0x44 (kind 0x4);
 * "Frame_Title_OffsetY_WithExplanation" at +0x48 (kind 0x4); "Frame_Pad_OffsetX" at +0x4c (kind
 * 0x4); "Frame_Pad_OffsetY" at +0x50 (kind 0x4); "Frame_Explanation_OffsetX" at +0x54 (kind 0x4);
 * "Frame_Explanation_OffsetY" at +0x58 (kind 0x4); "FrameStride" at +0x5c (kind 0x4);
 * "DrawSecondaryMax" at +0x60 (kind 0x0); "EntryOffsetX" at +0x64 (kind 0x4); then the registry's
 * entry (0x874cf3) */
/* derived name: the registrations of "GuideSystemTask", "GuideUIParameters", in this order, each its own block */
void FUN_00872c10()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_581e3a0) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0x0, 0x0, Name("IsSkipJumpCheck", false), noTypeName(), 0x1b0);
            fields.push(field);
            fields.lock.unlock();
            D_581e3a0 = FUN_00cbb0e0(D_5945a38, guideSystemTaskName(), taskName().index, 0x1b8,
                                     &fields, 0x100, FUN_00872a80, FUN_00872c00, 0, 0);
        }
        D_16dc090 = saved;
    }
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_581e398) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0x4, 0x0, Name("PrimaryPositionX", false), noTypeName(), 0x24);
            fields.push(field);
            field.set(0x4, 0x0, Name("PrimaryPositionY", false), noTypeName(), 0x28);
            fields.push(field);
            field.set(0x4, 0x0, Name("SecondaryPositionX", false), noTypeName(), 0x2c);
            fields.push(field);
            field.set(0x4, 0x0, Name("SecondaryPositionY", false), noTypeName(), 0x30);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Width", false), noTypeName(), 0x34);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Width_NoTitle", false), noTypeName(), 0x38);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Height", false), noTypeName(), 0x3c);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Title_OffsetX", false), noTypeName(), 0x40);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Title_OffsetY", false), noTypeName(), 0x44);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Title_OffsetY_WithExplanation", false), noTypeName(),
                      0x48);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Pad_OffsetX", false), noTypeName(), 0x4c);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Pad_OffsetY", false), noTypeName(), 0x50);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Explanation_OffsetX", false), noTypeName(), 0x54);
            fields.push(field);
            field.set(0x4, 0x0, Name("Frame_Explanation_OffsetY", false), noTypeName(), 0x58);
            fields.push(field);
            field.set(0x4, 0x0, Name("FrameStride", false), noTypeName(), 0x5c);
            fields.push(field);
            field.set(0x0, 0x0, Name("DrawSecondaryMax", false), noTypeName(), 0x60);
            fields.push(field);
            field.set(0x4, 0x0, Name("EntryOffsetX", false), noTypeName(), 0x64);
            fields.push(field);
            fields.lock.unlock();
            D_581e398 = FUN_00cbb0e0(D_5945a38, guideUIParametersName(), D_5949950[0].index, 0x68,
                                     &fields, 0x100, FUN_00872910, FUN_00872a70, 0, 0);
        }
        D_16dc090 = saved;
    }
}
