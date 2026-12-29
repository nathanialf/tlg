/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object013b9d70.h"
#include "tlg_game_object016b7ea0.h"
#include "tlg_game_object016baa48.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_registertype.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: the task types' creators and deleters, and the types */
Object016b9108 *FUN_00c3e2a0(void *, const Name &name);
void FUN_00c3e410(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d98;
Object016b9108 *FUN_00c3e420(void *, const Name &name);
void FUN_00c3e590(Object00cb65f0 *object);
extern Type00503fb0 *D_5938da0;
Object016b9108 *FUN_00c3e5a0(void *, const Name &name);
void FUN_00c3e710(Object00cb65f0 *object);
extern Type00503fb0 *D_5938da8;
Object016b9108 *FUN_00c3a3a0(void *, const Name &name);
void FUN_00c3a510(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c48;
Object016b9108 *FUN_00c3a520(void *, const Name &name);
void FUN_00c3a690(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c50;
Object016b9108 *FUN_00c3a6a0(void *, const Name &name);
void FUN_00c3a810(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c58;
Object016b9108 *FUN_00c3a820(void *, const Name &name);
void FUN_00c3a990(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c60;
Object016b9108 *FUN_00c3a9a0(void *, const Name &name);
void FUN_00c3ab10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c68;
Object016b9108 *FUN_00c3ab20(void *, const Name &name);
void FUN_00c3ac90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c70;
Object016b9108 *FUN_00c3aca0(void *, const Name &name);
void FUN_00c3ae10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c78;
Object016b9108 *FUN_00c3ae20(void *, const Name &name);
void FUN_00c3af90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c80;
Object016b9108 *FUN_00c3d9a0(void *, const Name &name);
void FUN_00c3db10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d68;
Object016b9108 *FUN_00c3db20(void *, const Name &name);
void FUN_00c3dc90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d70;
Object016b9108 *FUN_00c3dca0(void *, const Name &name);
void FUN_00c3de10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d78;
Object016b9108 *FUN_00c3de20(void *, const Name &name);
void FUN_00c3df90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d80;
Object016b9108 *FUN_00c3dfa0(void *, const Name &name);
void FUN_00c3e110(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d88;
Object016b9108 *FUN_00c3e120(void *, const Name &name);
void FUN_00c3e290(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d90;
Object016b9108 *FUN_00c3b120(void *, const Name &name);
void FUN_00c3b290(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c90;
Object016b9108 *FUN_00c3b420(void *, const Name &name);
void FUN_00c3b590(Object00cb65f0 *object);
extern Type00503fb0 *D_5938ca0;
Object016b9108 *FUN_00c3b5a0(void *, const Name &name);
void FUN_00c3b710(Object00cb65f0 *object);
extern Type00503fb0 *D_5938ca8;
Object016b9108 *FUN_00c3b2a0(void *, const Name &name);
void FUN_00c3b410(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c98;
Object016b9108 *FUN_00c3b720(void *, const Name &name);
void FUN_00c3b890(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cb0;
Object016b9108 *FUN_00c3b8a0(void *, const Name &name);
void FUN_00c3ba10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cb8;
Object016b9108 *FUN_00c3bea0(void *, const Name &name);
void FUN_00c3c010(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cd8;
Object016b9108 *FUN_00c3c020(void *, const Name &name);
void FUN_00c3c190(Object00cb65f0 *object);
extern Type00503fb0 *D_5938ce0;
Object016b9108 *FUN_00c3c1a0(void *, const Name &name);
void FUN_00c3c310(Object00cb65f0 *object);
extern Type00503fb0 *D_5938ce8;
Object016b9108 *FUN_00c3ba20(void *, const Name &name);
void FUN_00c3bb90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cc0;
Object016b9108 *FUN_00c3bba0(void *, const Name &name);
void FUN_00c3bd10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cc8;
Object016b9108 *FUN_00c3bd20(void *, const Name &name);
void FUN_00c3be90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cd0;
Object016b9108 *FUN_00c3afa0(void *, const Name &name);
void FUN_00c3b110(Object00cb65f0 *object);
extern Type00503fb0 *D_5938c88;
Object016b9108 *FUN_00c3c320(void *, const Name &name);
void FUN_00c3c490(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cf0;
Object016b9108 *FUN_00c3c4a0(void *, const Name &name);
void FUN_00c3c610(Object00cb65f0 *object);
extern Type00503fb0 *D_5938cf8;
Object016b9108 *FUN_00c3c620(void *, const Name &name);
void FUN_00c3c790(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d00;
Object016b9108 *FUN_00c3c7a0(void *, const Name &name);
void FUN_00c3c910(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d08;
Object016b9108 *FUN_00c3c920(void *, const Name &name);
void FUN_00c3ca90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d10;
Object016b9108 *FUN_00c3caa0(void *, const Name &name);
void FUN_00c3cc10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d18;
Object016b9108 *FUN_00c3cc20(void *, const Name &name);
void FUN_00c3cd90(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d20;
Object016b9108 *FUN_00c3cda0(void *, const Name &name);
void FUN_00c3cf10(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d28;
Object016b9108 *FUN_00c3cf20(void *, const Name &name);
void FUN_00c3d090(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d30;
Object016b9108 *FUN_00c3d0a0(void *, const Name &name);
void FUN_00c3d210(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d38;
Object016b9108 *FUN_00c3d220(void *, const Name &name);
void FUN_00c3d390(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d40;
Object016b9108 *FUN_00c3d3a0(void *, const Name &name);
void FUN_00c3d510(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d48;
Object016b9108 *FUN_00c3d520(void *, const Name &name);
void FUN_00c3d690(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d50;
Object016b9108 *FUN_00c3d6a0(void *, const Name &name);
void FUN_00c3d810(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d58;
Object016b9108 *FUN_00c3d820(void *, const Name &name);
void FUN_00c3d990(Object00cb65f0 *object);
extern Type00503fb0 *D_5938d60;

extern Type00503fb0 *D_5989ad0;                     /* derived name: "Task" */
extern Type00503fb0 *D_5949608;                     /* derived name: the stream buffer's type */
extern AtomicRef0045c470<Object016b9108> D_598a018; /* derived name: the wind's buffer */
extern Float4A D_598a020;                           /* derived name: the wind's force */

/* derived names: a value a shader reads, with the buffer it is written to
 * (the stores at 0xc4cbfc to 0xc4cc2c) */
struct Constant0593a190 {
    const void *value;
    int size;
    int count;
    Object016b9108 *buffer;
    int offset;
};

extern Constant0593a190 D_593a190; /* derived name */

void FUN_00cf1c10();

/* derived name: a guarded name static (0x57c93b0, guard 0x57c93a8) */
inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

/* derived name: a guarded name static (0x5939058) */
inline const Name &computeFrameTaskName() /* derived name */
{
    static Name D_5939058("ComputeFrameTask", false);
    return D_5939058;
}

/* derived name: the registration of "ComputeFrameTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc3e9d2) */
inline void registerComputeFrameTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d98) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d98 = FUN_00cbb0e0(D_5945a38, computeFrameTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3e2a0, FUN_00c3e410, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5939068) */
inline const Name &renderFrameTaskName() /* derived name */
{
    static Name D_5939068("RenderFrameTask", false);
    return D_5939068;
}

/* derived name: the registration of "RenderFrameTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc3edf2) */
inline void registerRenderFrameTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938da0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938da0 = FUN_00cbb0e0(D_5945a38, renderFrameTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3e420, FUN_00c3e590, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5939078) */
inline const Name &flipScreenTaskName() /* derived name */
{
    static Name D_5939078("FlipScreenTask", false);
    return D_5939078;
}

/* derived name: the registration of "FlipScreenTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc3f212) */
inline void registerFlipScreenTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938da8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938da8 = FUN_00cbb0e0(D_5945a38, flipScreenTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3e5a0, FUN_00c3e710, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938db8) */
inline const Name &resourceTaskName() /* derived name */
{
    static Name D_5938db8("ResourceTask", false);
    return D_5938db8;
}

/* derived name: the registration of "ResourceTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc3f632) */
inline void registerResourceTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c48) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c48 = FUN_00cbb0e0(D_5945a38, resourceTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3a3a0, FUN_00c3a510, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938dc8) */
inline const Name &eventTaskName() /* derived name */
{
    static Name D_5938dc8("EventTask", false);
    return D_5938dc8;
}

/* derived name: the registration of "EventTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc3fa52) */
inline void registerEventTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c50) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c50 = FUN_00cbb0e0(D_5945a38, eventTaskName(), taskName().index, 0x98, &fields, 0x100,
                                 FUN_00c3a520, FUN_00c3a690, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938dd8) */
inline const Name &eventPrePhysicsTaskName() /* derived name */
{
    static Name D_5938dd8("EventPrePhysicsTask", false);
    return D_5938dd8;
}

/* derived name: the registration of "EventPrePhysicsTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc3fe72) */
inline void registerEventPrePhysicsTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c58) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c58 = FUN_00cbb0e0(D_5945a38, eventPrePhysicsTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3a6a0, FUN_00c3a810, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938de8) */
inline const Name &eventBeginFrameTaskName() /* derived name */
{
    static Name D_5938de8("EventBeginFrameTask", false);
    return D_5938de8;
}

/* derived name: the registration of "EventBeginFrameTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc40292) */
inline void registerEventBeginFrameTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c60) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c60 = FUN_00cbb0e0(D_5945a38, eventBeginFrameTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3a820, FUN_00c3a990, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938df8) */
inline const Name &gameTaskName() /* derived name */
{
    static Name D_5938df8("GameTask", false);
    return D_5938df8;
}

/* derived name: the registration of "GameTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc406b2) */
inline void registerGameTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c68) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c68 = FUN_00cbb0e0(D_5945a38, gameTaskName(), taskName().index, 0x98, &fields, 0x100,
                                 FUN_00c3a9a0, FUN_00c3ab10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e08) */
inline const Name &worldTransformTaskName() /* derived name */
{
    static Name D_5938e08("WorldTransformTask", false);
    return D_5938e08;
}

/* derived name: the registration of "WorldTransformTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc40ad2) */
inline void registerWorldTransformTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c70) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c70 = FUN_00cbb0e0(D_5945a38, worldTransformTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3ab20, FUN_00c3ac90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e18) */
inline const Name &worldTaskName() /* derived name */
{
    static Name D_5938e18("WorldTask", false);
    return D_5938e18;
}

/* derived name: the registration of "WorldTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc40ef2) */
inline void registerWorldTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c78) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c78 = FUN_00cbb0e0(D_5945a38, worldTaskName(), taskName().index, 0x98, &fields, 0x100,
                                 FUN_00c3aca0, FUN_00c3ae10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e28) */
inline const Name &worldVolumesTaskName() /* derived name */
{
    static Name D_5938e28("WorldVolumesTask", false);
    return D_5938e28;
}

/* derived name: the registration of "WorldVolumesTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc41312) */
inline void registerWorldVolumesTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c80) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c80 = FUN_00cbb0e0(D_5945a38, worldVolumesTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3ae20, FUN_00c3af90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938ff8) */
inline const Name &gatherSceneOnlyTaskName() /* derived name */
{
    static Name D_5938ff8("GatherSceneOnlyTask", false);
    return D_5938ff8;
}

/* derived name: the registration of "GatherSceneOnlyTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc41732) */
inline void registerGatherSceneOnlyTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d68) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d68 = FUN_00cbb0e0(D_5945a38, gatherSceneOnlyTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3d9a0, FUN_00c3db10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5939008) */
inline const Name &sceneCullTaskName() /* derived name */
{
    static Name D_5939008("SceneCullTask", false);
    return D_5939008;
}

/* derived name: the registration of "SceneCullTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc41b52) */
inline void registerSceneCullTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d70) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d70 = FUN_00cbb0e0(D_5945a38, sceneCullTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3db20, FUN_00c3dc90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5939018) */
inline const Name &prepareSkinTaskName() /* derived name */
{
    static Name D_5939018("PrepareSkinTask", false);
    return D_5939018;
}

/* derived name: the registration of "PrepareSkinTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc41f72) */
inline void registerPrepareSkinTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d78) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d78 = FUN_00cbb0e0(D_5945a38, prepareSkinTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3dca0, FUN_00c3de10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5939028) */
inline const Name &prepareSceneTaskName() /* derived name */
{
    static Name D_5939028("PrepareSceneTask", false);
    return D_5939028;
}

/* derived name: the registration of "PrepareSceneTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc42392) */
inline void registerPrepareSceneTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d80) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d80 = FUN_00cbb0e0(D_5945a38, prepareSceneTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3de20, FUN_00c3df90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5939038) */
inline const Name &prepareMaterialTaskName() /* derived name */
{
    static Name D_5939038("PrepareMaterialTask", false);
    return D_5939038;
}

/* derived name: the registration of "PrepareMaterialTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc427b2) */
inline void registerPrepareMaterialTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d88) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d88 = FUN_00cbb0e0(D_5945a38, prepareMaterialTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3dfa0, FUN_00c3e110, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5939048) */
inline const Name &sceneDrawTaskName() /* derived name */
{
    static Name D_5939048("SceneDrawTask", false);
    return D_5939048;
}

/* derived name: the registration of "SceneDrawTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc42bd2) */
inline void registerSceneDrawTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d90) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d90 = FUN_00cbb0e0(D_5945a38, sceneDrawTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3e120, FUN_00c3e290, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e48) */
inline const Name &particleProcTaskName() /* derived name */
{
    static Name D_5938e48("ParticleProcTask", false);
    return D_5938e48;
}

/* derived name: the registration of "ParticleProcTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc42ff2) */
inline void registerParticleProcTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c90) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c90 = FUN_00cbb0e0(D_5945a38, particleProcTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3b120, FUN_00c3b290, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e68) */
inline const Name &particleColSimTaskName() /* derived name */
{
    static Name D_5938e68("ParticleColSimTask", false);
    return D_5938e68;
}

/* derived name: the registration of "ParticleColSimTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc43412) */
inline void registerParticleColSimTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938ca0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938ca0 = FUN_00cbb0e0(D_5945a38, particleColSimTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3b420, FUN_00c3b590, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e78) */
inline const Name &modifierTaskName() /* derived name */
{
    static Name D_5938e78("ModifierTask", false);
    return D_5938e78;
}

/* derived name: the registration of "ModifierTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc43832) */
inline void registerModifierTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938ca8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938ca8 = FUN_00cbb0e0(D_5945a38, modifierTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3b5a0, FUN_00c3b710, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e58) */
inline const Name &particleSimTaskName() /* derived name */
{
    static Name D_5938e58("ParticleSimTask", false);
    return D_5938e58;
}

/* derived name: the registration of "ParticleSimTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc43c52) */
inline void registerParticleSimTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c98) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c98 = FUN_00cbb0e0(D_5945a38, particleSimTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3b2a0, FUN_00c3b410, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e88) */
inline const Name &animationTickTaskName() /* derived name */
{
    static Name D_5938e88("AnimationTickTask", false);
    return D_5938e88;
}

/* derived name: the registration of "AnimationTickTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc44072) */
inline void registerAnimationTickTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cb0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cb0 = FUN_00cbb0e0(D_5945a38, animationTickTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3b720, FUN_00c3b890, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e98) */
inline const Name &animPostPhysicsTaskName() /* derived name */
{
    static Name D_5938e98("AnimPostPhysicsTask", false);
    return D_5938e98;
}

/* derived name: the registration of "AnimPostPhysicsTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc44492) */
inline void registerAnimPostPhysicsTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cb8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cb8 = FUN_00cbb0e0(D_5945a38, animPostPhysicsTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3b8a0, FUN_00c3ba10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938ed8) */
inline const Name &rbSnoopTickTaskName() /* derived name */
{
    static Name D_5938ed8("RBSnoopTickTask", false);
    return D_5938ed8;
}

/* derived name: the registration of "RBSnoopTickTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc448b2) */
inline void registerRBSnoopTickTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cd8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cd8 = FUN_00cbb0e0(D_5945a38, rbSnoopTickTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3bea0, FUN_00c3c010, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938ee8) */
inline const Name &rbSnoopPreProcessTaskName() /* derived name */
{
    static Name D_5938ee8("RBSnoopPreProcessTask", false);
    return D_5938ee8;
}

/* derived name: the registration of "RBSnoopPreProcessTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc44cd2) */
inline void registerRBSnoopPreProcessTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938ce0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938ce0 = FUN_00cbb0e0(D_5945a38, rbSnoopPreProcessTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3c020, FUN_00c3c190, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938ef8) */
inline const Name &rbSnoopPostProcessTaskName() /* derived name */
{
    static Name D_5938ef8("RBSnoopPostProcessTask", false);
    return D_5938ef8;
}

/* derived name: the registration of "RBSnoopPostProcessTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc450f2) */
inline void registerRBSnoopPostProcessTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938ce8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938ce8 = FUN_00cbb0e0(D_5945a38, rbSnoopPostProcessTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3c1a0, FUN_00c3c310, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938ea8) */
inline const Name &ragdollStartTaskName() /* derived name */
{
    static Name D_5938ea8("RagdollStartTask", false);
    return D_5938ea8;
}

/* derived name: the registration of "RagdollStartTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc45512) */
inline void registerRagdollStartTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cc0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cc0 = FUN_00cbb0e0(D_5945a38, ragdollStartTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3ba20, FUN_00c3bb90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938eb8) */
inline const Name &ragdollPrePhysicsTaskName() /* derived name */
{
    static Name D_5938eb8("RagdollPrePhysicsTask", false);
    return D_5938eb8;
}

/* derived name: the registration of "RagdollPrePhysicsTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc45932) */
inline void registerRagdollPrePhysicsTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cc8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cc8 = FUN_00cbb0e0(D_5945a38, ragdollPrePhysicsTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3bba0, FUN_00c3bd10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938ec8) */
inline const Name &ragdollPostPhysicsTaskName() /* derived name */
{
    static Name D_5938ec8("RagdollPostPhysicsTask", false);
    return D_5938ec8;
}

/* derived name: the registration of "RagdollPostPhysicsTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc45d52) */
inline void registerRagdollPostPhysicsTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cd0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cd0 = FUN_00cbb0e0(D_5945a38, ragdollPostPhysicsTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3bd20, FUN_00c3be90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938e38) */
inline const Name &worldPostAnimTaskName() /* derived name */
{
    static Name D_5938e38("WorldPostAnimTask", false);
    return D_5938e38;
}

/* derived name: the registration of "WorldPostAnimTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc46172) */
inline void registerWorldPostAnimTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938c88) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938c88 = FUN_00cbb0e0(D_5945a38, worldPostAnimTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3afa0, FUN_00c3b110, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f08) */
inline const Name &physicsCharacterPreProcTaskName() /* derived name */
{
    static Name D_5938f08("PhysicsCharacterPreProcTask", false);
    return D_5938f08;
}

/* derived name: the registration of "PhysicsCharacterPreProcTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc46592) */
inline void registerPhysicsCharacterPreProcTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cf0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cf0 = FUN_00cbb0e0(D_5945a38, physicsCharacterPreProcTaskName(), taskName().index,
                                 0x98, &fields, 0x100, FUN_00c3c320, FUN_00c3c490, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f18) */
inline const Name &physicsBeginTaskName() /* derived name */
{
    static Name D_5938f18("PhysicsBeginTask", false);
    return D_5938f18;
}

/* derived name: the registration of "PhysicsBeginTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc469b2) */
inline void registerPhysicsBeginTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938cf8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938cf8 = FUN_00cbb0e0(D_5945a38, physicsBeginTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3c4a0, FUN_00c3c610, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f28) */
inline const Name &physicsBeginPhaseTaskName() /* derived name */
{
    static Name D_5938f28("PhysicsBeginPhaseTask", false);
    return D_5938f28;
}

/* derived name: the registration of "PhysicsBeginPhaseTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc46dd2) */
inline void registerPhysicsBeginPhaseTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d00) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d00 = FUN_00cbb0e0(D_5945a38, physicsBeginPhaseTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3c620, FUN_00c3c790, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f38) */
inline const Name &physicsUpdatePhaseTaskName() /* derived name */
{
    static Name D_5938f38("PhysicsUpdatePhaseTask", false);
    return D_5938f38;
}

/* derived name: the registration of "PhysicsUpdatePhaseTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc47152) */
inline void registerPhysicsUpdatePhaseTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d08) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d08 = FUN_00cbb0e0(D_5945a38, physicsUpdatePhaseTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3c7a0, FUN_00c3c910, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f48) */
inline const Name &physicsEndPhaseTaskName() /* derived name */
{
    static Name D_5938f48("PhysicsEndPhaseTask", false);
    return D_5938f48;
}

/* derived name: the registration of "PhysicsEndPhaseTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc474d2) */
inline void registerPhysicsEndPhaseTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d10) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d10 = FUN_00cbb0e0(D_5945a38, physicsEndPhaseTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3c920, FUN_00c3ca90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f58) */
inline const Name &physicsBatchRaycastTaskName() /* derived name */
{
    static Name D_5938f58("PhysicsBatchRaycastTask", false);
    return D_5938f58;
}

/* derived name: the registration of "PhysicsBatchRaycastTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc47a92) */
inline void registerPhysicsBatchRaycastTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d18) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d18 = FUN_00cbb0e0(D_5945a38, physicsBatchRaycastTaskName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_00c3caa0, FUN_00c3cc10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f68) */
inline const Name &physicsEndTaskName() /* derived name */
{
    static Name D_5938f68("PhysicsEndTask", false);
    return D_5938f68;
}

/* derived name: the registration of "PhysicsEndTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc47eb2) */
inline void registerPhysicsEndTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d20) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d20 = FUN_00cbb0e0(D_5945a38, physicsEndTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3cc20, FUN_00c3cd90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f78) */
inline const Name &physicsCharacterColliderFeedbackTaskName() /* derived name */
{
    static Name D_5938f78("PhysicsCharacterColliderFeedbackTask", false);
    return D_5938f78;
}

/* derived name: the registration of "PhysicsCharacterColliderFeedbackTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc482d2) */
inline void registerPhysicsCharacterColliderFeedbackTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d28) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d28 =
            FUN_00cbb0e0(D_5945a38, physicsCharacterColliderFeedbackTaskName(), taskName().index,
                         0x98, &fields, 0x100, FUN_00c3cda0, FUN_00c3cf10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f88) */
inline const Name &physicsCharacterPostProcTaskName() /* derived name */
{
    static Name D_5938f88("PhysicsCharacterPostProcTask", false);
    return D_5938f88;
}

/* derived name: the registration of "PhysicsCharacterPostProcTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc486f2) */
inline void registerPhysicsCharacterPostProcTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d30) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d30 = FUN_00cbb0e0(D_5945a38, physicsCharacterPostProcTaskName(), taskName().index,
                                 0x98, &fields, 0x100, FUN_00c3cf20, FUN_00c3d090, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938f98) */
inline const Name &scriptMgrTaskName() /* derived name */
{
    static Name D_5938f98("ScriptMgrTask", false);
    return D_5938f98;
}

/* derived name: the registration of "ScriptMgrTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc48b12) */
inline void registerScriptMgrTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d38) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d38 = FUN_00cbb0e0(D_5945a38, scriptMgrTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3d0a0, FUN_00c3d210, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938fa8) */
inline const Name &luaTickTaskName() /* derived name */
{
    static Name D_5938fa8("LuaTickTask", false);
    return D_5938fa8;
}

/* derived name: the registration of "LuaTickTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc48f32) */
inline void registerLuaTickTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d40) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d40 = FUN_00cbb0e0(D_5945a38, luaTickTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3d220, FUN_00c3d390, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938fb8) */
inline const Name &scriptMgrGcTaskName() /* derived name */
{
    static Name D_5938fb8("ScriptMgrGcTask", false);
    return D_5938fb8;
}

/* derived name: the registration of "ScriptMgrGcTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc49352) */
inline void registerScriptMgrGcTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d48) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d48 = FUN_00cbb0e0(D_5945a38, scriptMgrGcTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3d3a0, FUN_00c3d510, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938fc8) */
inline const Name &soundMgrPreTaskName() /* derived name */
{
    static Name D_5938fc8("SoundMgrPreTask", false);
    return D_5938fc8;
}

/* derived name: the registration of "SoundMgrPreTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc49772) */
inline void registerSoundMgrPreTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d50) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d50 = FUN_00cbb0e0(D_5945a38, soundMgrPreTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3d520, FUN_00c3d690, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938fd8) */
inline const Name &soundMgrTaskName() /* derived name */
{
    static Name D_5938fd8("SoundMgrTask", false);
    return D_5938fd8;
}

/* derived name: the registration of "SoundMgrTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc49b92) */
inline void registerSoundMgrTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d58) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d58 = FUN_00cbb0e0(D_5945a38, soundMgrTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3d6a0, FUN_00c3d810, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5938fe8) */
inline const Name &editorTaskName() /* derived name */
{
    static Name D_5938fe8("EditorTask", false);
    return D_5938fe8;
}

/* derived name: the registration of "EditorTask" under "Task" (0x98 bytes), no
 * field of its own (the entry at 0xc49fb2) */
inline void registerEditorTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938d60) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938d60 = FUN_00cbb0e0(D_5945a38, editorTaskName(), taskName().index, 0x98, &fields,
                                 0x100, FUN_00c3d820, FUN_00c3d990, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x593aa88, guard 0x593aa80) */
inline const Name &startupScriptName() /* derived name */
{
    static Name D_593aa88("system/scripts/startup", false);
    return D_593aa88;
}

/* NONMATCHING: FUN_00c3e720, 12834 of 12834 instructions, 11503 equal; 58697 bytes for
 * 58693. The frame is 0x6348 for 0x6328. The base keeps the last three formatted names
 * (0xc4c5f8, 0xc4c6e7, 0xc4c7d8) at rbp-0x1038 to -0x3050 and the first three (from
 * 0xc475de) below them, at -0x4058 to -0x6068; here the first three stand above. */
/* registers the game's task types, makes a task of each and links them */
int Object00c324b0::slot21()
{
    registerComputeFrameTask();
    Object016c81c0 *task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:ComputeFrame"), D_5938d98));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerRenderFrameTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:RenderFrame"), D_5938da0));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerFlipScreenTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:FlipScreen"), D_5938da8));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerResourceTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:Resource"), D_5938c48));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerEventTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:Event"), D_5938c50));
    D_5989c08->addTask(task);
    registerEventPrePhysicsTask();
    task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:EventPrePhysics"), D_5938c58));
    D_5989c08->addTask(task);
    registerEventBeginFrameTask();
    task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:EventBeginFrame"), D_5938c60));
    D_5989c08->addTask(task);
    registerGameTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:Game"), D_5938c68));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerWorldTransformTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:WorldTransform"), D_5938c70));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerWorldTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:World"), D_5938c78));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerWorldVolumesTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:WorldVolumes"), D_5938c80));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerGatherSceneOnlyTask();
    task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:GatherSceneOnly"), D_5938d68));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerSceneCullTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:SceneCull"), D_5938d70));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerPrepareSkinTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:PrepareSkin"), D_5938d78));
    D_5989c08->addTask(task);
    registerPrepareSceneTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:PrepareScene"), D_5938d80));
    D_5989c08->addTask(task);
    registerPrepareMaterialTask();
    task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:PrepareMaterial"), D_5938d88));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerSceneDrawTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:SceneDraw"), D_5938d90));
    D_5989c08->addTask(task);
    task->flags84 |= 0x10;
    registerParticleProcTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:ParticleProc"), D_5938c90));
    D_5989c08->addTask(task);
    registerParticleColSimTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:ParticleColSim"), D_5938ca0));
    D_5989c08->addTask(task);
    registerModifierTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:Modifier"), D_5938ca8));
    D_5989c08->addTask(task);
    registerParticleSimTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:ParticleSim"), D_5938c98));
    D_5989c08->addTask(task);
    registerAnimationTickTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:AnimationTick"), D_5938cb0));
    D_5989c08->addTask(task);
    registerAnimPostPhysicsTask();
    task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:AnimPostPhysics"), D_5938cb8));
    D_5989c08->addTask(task);
    registerRBSnoopTickTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:RBSnoopTick"), D_5938cd8));
    D_5989c08->addTask(task);
    registerRBSnoopPreProcessTask();
    task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:RBSnoopPreProcess"), D_5938ce0));
    D_5989c08->addTask(task);
    registerRBSnoopPostProcessTask();
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name("Task:RBSnoopPostProcess"), D_5938ce8));
    D_5989c08->addTask(task);
    registerRagdollStartTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:RagdollStart"), D_5938cc0));
    D_5989c08->addTask(task);
    registerRagdollPrePhysicsTask();
    task =
        static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:RagdollPrePhysics"), D_5938cc8));
    D_5989c08->addTask(task);
    registerRagdollPostPhysicsTask();
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name("Task:RagdollPostPhysics"), D_5938cd0));
    D_5989c08->addTask(task);
    registerWorldPostAnimTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:WorldPostAnim"), D_5938c88));
    D_5989c08->addTask(task);
    registerPhysicsCharacterPreProcTask();
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name("Task:PhysicsCharacterPreProc"), D_5938cf0));
    D_5989c08->addTask(task);
    registerPhysicsBeginTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:PhysicsBegin"), D_5938cf8));
    D_5989c08->addTask(task);
    registerPhysicsBeginPhaseTask();
    registerPhysicsUpdatePhaseTask();
    registerPhysicsEndPhaseTask();
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name(String01331840("Task:PhysicsBeginPhase%d", 0)), D_5938d00));
    D_5989c08->addTask(task);
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name(String01331840("Task:PhysicsUpdatePhase%d", 0)), D_5938d08));
    D_5989c08->addTask(task);
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name(String01331840("Task:PhysicsEndPhase%d", 0)), D_5938d10));
    D_5989c08->addTask(task);
    registerPhysicsBatchRaycastTask();
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name("Task:PhysicsBatchRaycast"), D_5938d18));
    D_5989c08->addTask(task);
    registerPhysicsEndTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:PhysicsEnd"), D_5938d20));
    D_5989c08->addTask(task);
    registerPhysicsCharacterColliderFeedbackTask();
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name("Task:PhysicsCharacterColliderFeedback"), D_5938d28));
    D_5989c08->addTask(task);
    registerPhysicsCharacterPostProcTask();
    task = static_cast<Object016c81c0 *>(
        D_5945a38->object(Name("Task:PhysicsCharacterPostProc"), D_5938d30));
    D_5989c08->addTask(task);
    registerScriptMgrTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:ScriptMgr"), D_5938d38));
    D_5989c08->addTask(task);
    registerLuaTickTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:LuaTick"), D_5938d40));
    D_5989c08->addTask(task);
    registerScriptMgrGcTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:ScriptMgrGc"), D_5938d48));
    D_5989c08->addTask(task);
    registerSoundMgrPreTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:SoundMgrPre"), D_5938d50));
    D_5989c08->addTask(task);
    registerSoundMgrTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:SoundMgr"), D_5938d58));
    D_5989c08->addTask(task);
    registerEditorTask();
    task = static_cast<Object016c81c0 *>(D_5945a38->object(Name("Task:Editor"), D_5938d60));
    D_5989c08->addTask(task);
    D_5938c40->unknown38->request(startupScriptName(), 0, 0, 0, 0);
    FUN_00cf1c10();

    Object016c81c0 *computeFrame = findNamed<Object016c81c0>(Name("Task:ComputeFrame"), D_5989ad0);
    Object016c81c0 *renderFrame = findNamed<Object016c81c0>(Name("Task:RenderFrame"), D_5989ad0);
    Object016c81c0 *flipScreen = findNamed<Object016c81c0>(Name("Task:FlipScreen"), D_5989ad0);
    Object016c81c0 *resource = findNamed<Object016c81c0>(Name("Task:Resource"), D_5989ad0);
    Object016c81c0 *event = findNamed<Object016c81c0>(Name("Task:Event"), D_5989ad0);
    Object016c81c0 *eventPrePhysics =
        findNamed<Object016c81c0>(Name("Task:EventPrePhysics"), D_5989ad0);
    Object016c81c0 *eventBeginFrame =
        findNamed<Object016c81c0>(Name("Task:EventBeginFrame"), D_5989ad0);
    Object016c81c0 *game = findNamed<Object016c81c0>(Name("Task:Game"), D_5989ad0);
    Object016c81c0 *worldTransform =
        findNamed<Object016c81c0>(Name("Task:WorldTransform"), D_5989ad0);
    Object016c81c0 *world = findNamed<Object016c81c0>(Name("Task:World"), D_5989ad0);
    Object016c81c0 *worldVolumes = findNamed<Object016c81c0>(Name("Task:WorldVolumes"), D_5989ad0);
    Object016c81c0 *gatherSceneOnly =
        findNamed<Object016c81c0>(Name("Task:GatherSceneOnly"), D_5989ad0);
    Object016c81c0 *sceneCull = findNamed<Object016c81c0>(Name("Task:SceneCull"), D_5989ad0);
    Object016c81c0 *prepareSkin = findNamed<Object016c81c0>(Name("Task:PrepareSkin"), D_5989ad0);
    Object016c81c0 *prepareScene = findNamed<Object016c81c0>(Name("Task:PrepareScene"), D_5989ad0);
    Object016c81c0 *prepareMaterial =
        findNamed<Object016c81c0>(Name("Task:PrepareMaterial"), D_5989ad0);
    Object016c81c0 *sceneDraw = findNamed<Object016c81c0>(Name("Task:SceneDraw"), D_5989ad0);
    Object016c81c0 *particleProc = findNamed<Object016c81c0>(Name("Task:ParticleProc"), D_5989ad0);
    Object016c81c0 *particleColSim =
        findNamed<Object016c81c0>(Name("Task:ParticleColSim"), D_5989ad0);
    Object016c81c0 *modifier = findNamed<Object016c81c0>(Name("Task:Modifier"), D_5989ad0);
    Object016c81c0 *particleSim = findNamed<Object016c81c0>(Name("Task:ParticleSim"), D_5989ad0);
    Object016c81c0 *animationTick =
        findNamed<Object016c81c0>(Name("Task:AnimationTick"), D_5989ad0);
    Object016c81c0 *animPostPhysics =
        findNamed<Object016c81c0>(Name("Task:AnimPostPhysics"), D_5989ad0);
    Object016c81c0 *rbSnoopTick = findNamed<Object016c81c0>(Name("Task:RBSnoopTick"), D_5989ad0);
    Object016c81c0 *rbSnoopPreProcess =
        findNamed<Object016c81c0>(Name("Task:RBSnoopPreProcess"), D_5989ad0);
    Object016c81c0 *rbSnoopPostProcess =
        findNamed<Object016c81c0>(Name("Task:RBSnoopPostProcess"), D_5989ad0);
    Object016c81c0 *ragdollStart = findNamed<Object016c81c0>(Name("Task:RagdollStart"), D_5989ad0);
    Object016c81c0 *ragdollPrePhysics =
        findNamed<Object016c81c0>(Name("Task:RagdollPrePhysics"), D_5989ad0);
    Object016c81c0 *ragdollPostPhysics =
        findNamed<Object016c81c0>(Name("Task:RagdollPostPhysics"), D_5989ad0);
    Object016c81c0 *worldPostAnim =
        findNamed<Object016c81c0>(Name("Task:WorldPostAnim"), D_5989ad0);
    Object016c81c0 *physicsCharacterPreProc =
        findNamed<Object016c81c0>(Name("Task:PhysicsCharacterPreProc"), D_5989ad0);
    Object016c81c0 *physicsBegin = findNamed<Object016c81c0>(Name("Task:PhysicsBegin"), D_5989ad0);
    Object016c81c0 *physicsBatchRaycast =
        findNamed<Object016c81c0>(Name("Task:PhysicsBatchRaycast"), D_5989ad0);
    Object016c81c0 *physicsEnd = findNamed<Object016c81c0>(Name("Task:PhysicsEnd"), D_5989ad0);
    Object016c81c0 *physicsCharacterColliderFeedback =
        findNamed<Object016c81c0>(Name("Task:PhysicsCharacterColliderFeedback"), D_5989ad0);
    Object016c81c0 *physicsCharacterPostProc =
        findNamed<Object016c81c0>(Name("Task:PhysicsCharacterPostProc"), D_5989ad0);
    Object016c81c0 *scriptMgr = findNamed<Object016c81c0>(Name("Task:ScriptMgr"), D_5989ad0);
    Object016c81c0 *luaTick = findNamed<Object016c81c0>(Name("Task:LuaTick"), D_5989ad0);
    Object016c81c0 *scriptMgrGc = findNamed<Object016c81c0>(Name("Task:ScriptMgrGc"), D_5989ad0);
    Object016c81c0 *soundMgrPre = findNamed<Object016c81c0>(Name("Task:SoundMgrPre"), D_5989ad0);
    Object016c81c0 *soundMgr = findNamed<Object016c81c0>(Name("Task:SoundMgr"), D_5989ad0);
    modifier->add(eventBeginFrame);
    worldTransform->add(game);
    worldTransform->add(scriptMgr);
    worldTransform->add(luaTick);
    particleProc->add(worldTransform);
    world->add(worldTransform);
    worldVolumes->add(world);
    worldVolumes->add(particleProc);
    sceneCull->flags84 |= 0x20;
    sceneCull->add(gatherSceneOnly);
    sceneCull->add(worldVolumes);
    prepareSkin->add(animationTick);
    prepareSkin->add(sceneCull);
    prepareScene->add(modifier);
    prepareScene->add(sceneCull);
    prepareMaterial->add(modifier);
    prepareMaterial->add(animationTick);
    sceneDraw->add(prepareSkin);
    sceneDraw->add(prepareScene);
    sceneDraw->add(prepareMaterial);
    computeFrame->add(sceneDraw);
    renderFrame->add(computeFrame);
    flipScreen->add(renderFrame);
    particleSim->add(world);
    particleSim->add(particleProc);
    particleColSim->add(world);
    particleColSim->add(particleProc);
    soundMgrPre->add(eventBeginFrame);
    soundMgr->add(soundMgrPre);
    soundMgr->flags84 |= 0x20;
    soundMgr->unknown88 = &D_5938c40->sound->unknown188;
    animationTick->add(world);
    ragdollStart->add(animationTick);
    physicsCharacterPreProc->add(ragdollStart);
    rbSnoopPreProcess->add(physicsCharacterPreProc);
    rbSnoopPreProcess->add(eventPrePhysics);
    physicsBegin->add(rbSnoopPreProcess);
    eventPrePhysics->add(animationTick);
    physicsBegin->add(eventPrePhysics);
    physicsBegin->add(modifier);
    physicsBegin->add(particleColSim);
    ragdollPrePhysics->add(physicsCharacterPreProc);
    resource->add(ragdollPrePhysics);
    String01331840 physicsBeginName("Task:PhysicsBeginPhase%d", 0);
    Object016c81c0 *physicsBeginPhase =
        findNamed<Object016c81c0>(Name(physicsBeginName), D_5989ad0);
    String01331840 physicsUpdateName("Task:PhysicsUpdatePhase%d", 0);
    Object016c81c0 *physicsUpdatePhase =
        findNamed<Object016c81c0>(Name(physicsUpdateName), D_5989ad0);
    String01331840 physicsEndName("Task:PhysicsEndPhase%d", 0);
    Object016c81c0 *physicsEndPhase = findNamed<Object016c81c0>(Name(physicsEndName), D_5989ad0);
    physicsBeginPhase->add(physicsBegin);
    physicsUpdatePhase->add(physicsBeginPhase);
    physicsEndPhase->add(physicsUpdatePhase);
    physicsBatchRaycast->add(physicsUpdatePhase);
    physicsEnd->add(physicsEndPhase);
    physicsCharacterColliderFeedback->add(physicsBatchRaycast);
    physicsCharacterColliderFeedback->add(physicsEnd);
    physicsCharacterPostProc->add(physicsCharacterColliderFeedback);
    eventBeginFrame->flags84 |= 8;
    eventPrePhysics->flags84 |= 8;
    event->flags84 |= 8;
    event->add(physicsEnd);
    event->add(scriptMgrGc);
    event->add(luaTick);
    scriptMgr->flags84 |= 8;
    scriptMgr->add(game);
    scriptMgr->add(eventBeginFrame);
    luaTick->flags84 |= 8;
    luaTick->add(scriptMgr);
    ragdollPostPhysics->add(physicsCharacterPostProc);
    animPostPhysics->add(physicsCharacterPostProc);
    worldPostAnim->add(animPostPhysics);
    scriptMgrGc->flags84 |= 8;
    scriptMgrGc->add(scriptMgr);
    scriptMgrGc->add(luaTick);
    event->add(physicsEnd);
    event->add(scriptMgrGc);
    rbSnoopTick->add(event);
    rbSnoopPostProcess->add(rbSnoopTick);

    D_598a018.set(D_5945a38->object(Name("_wind_force"), D_5949608));
    FUN_00d662a0(static_cast<Object016baa48 *>(D_598a018.get()), 1, 100, 64, 0, 0, 0, 0);
    static_cast<Object016baa48 *>(D_598a018.get())->buffer.flags |= 4;
    D_598a020 = Float4A();
    if (D_598a018.get()) {
        D_593a190.buffer = D_598a018.get();
        D_593a190.offset = 0;
    }
    D_593a190.value = &D_598a020;
    D_593a190.size = 32;
    D_593a190.count = 1;
    return this->game->FUN_00c18d50();
}
