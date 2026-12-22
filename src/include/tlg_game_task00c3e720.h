/* src/include/tlg_game_task00c3e720.h: the task classes FUN_00c3e720
 * registers, each a class on Object016c81c0 ("Task", tlg_game_object016c81c0.h)
 * named by its vtable (config/vtables.base.txt: each stored by its creator),
 * with its registered name beside it (regs: FUN_00c3e720 registers each with
 * 0x98 bytes, parent "Task"). None has members of its own: the creator stores
 * only the class's vptr after the base's constructor 0xd68470. The three
 * constants each passes are the creator's (`mov edx`, `mov ecx` or `xor ecx,
 * ecx`, `mov r8d` before the call). Every class name here is derived. */
#ifndef TLG_GAME_TASK00C3E720_H
#define TLG_GAME_TASK00C3E720_H

#include "tlg_game_object016c81c0.h"

/* "ResourceTask" (its creator FUN_00c3a3a0) */
class Object016d0778 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0778(const Name &name) : Object016c81c0(name, 0xfffaafbe, 4, 933) {}

    virtual ~Object016d0778();
};

/* "EventTask" (its creator FUN_00c3a520) */
class Object016d07c0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d07c0(const Name &name) : Object016c81c0(name, 0xffdda0dd, 5, 934) {}

    virtual ~Object016d07c0();
};

/* "EventPrePhysicsTask" (its creator FUN_00c3a6a0) */
class Object016d0808 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0808(const Name &name) : Object016c81c0(name, 0xffdda0dd, 5, 936) {}

    virtual ~Object016d0808();
};

/* "EventBeginFrameTask" (its creator FUN_00c3a820) */
class Object016d0850 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0850(const Name &name) : Object016c81c0(name, 0xffdda0dd, 5, 937) {}

    virtual ~Object016d0850();
};

/* "GameTask" (its creator FUN_00c3a9a0) */
class Object016d0898 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0898(const Name &name) : Object016c81c0(name, 0xffadd8e6, 0, 938) {}

    virtual ~Object016d0898();
};

/* "WorldTransformTask" (its creator FUN_00c3ab20) */
class Object016d08e0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d08e0(const Name &name) : Object016c81c0(name, 0xff008000, 22, 939) {}

    virtual ~Object016d08e0();
};

/* "WorldTask" (its creator FUN_00c3aca0) */
class Object016d0928 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0928(const Name &name) : Object016c81c0(name, 0xff008000, 22, 940) {}

    virtual ~Object016d0928();
};

/* "WorldVolumesTask" (its creator FUN_00c3ae20) */
class Object016d0970 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0970(const Name &name) : Object016c81c0(name, 0xff008000, 22, 941) {}

    virtual ~Object016d0970();
};

/* "WorldPostAnimTask" (its creator FUN_00c3afa0) */
class Object016d09b8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d09b8(const Name &name) : Object016c81c0(name, 0xff008000, 22, 942) {}

    virtual ~Object016d09b8();
};

/* "ParticleProcTask" (its creator FUN_00c3b120) */
class Object016d0a00 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0a00(const Name &name) : Object016c81c0(name, 0xff404040, 1, 943) {}

    virtual ~Object016d0a00();
};

/* "ParticleSimTask" (its creator FUN_00c3b2a0) */
class Object016d0a48 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0a48(const Name &name) : Object016c81c0(name, 0xff404040, 1, 944) {}

    virtual ~Object016d0a48();
};

/* "ParticleColSimTask" (its creator FUN_00c3b420) */
class Object016d0a90 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0a90(const Name &name) : Object016c81c0(name, 0xff404040, 1, 945) {}

    virtual ~Object016d0a90();
};

/* "ModifierTask" (its creator FUN_00c3b5a0) */
class Object016d0ad8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0ad8(const Name &name) : Object016c81c0(name, 0xff6a5acd, 2, 946) {}

    virtual ~Object016d0ad8();
};

/* "AnimationTickTask" (its creator FUN_00c3b720) */
class Object016d0b20 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0b20(const Name &name) : Object016c81c0(name, 0xfff433ff, 12, 947) {}

    virtual ~Object016d0b20();
};

/* "AnimPostPhysicsTask" (its creator FUN_00c3b8a0) */
class Object016d0b68 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0b68(const Name &name) : Object016c81c0(name, 0xfff433ff, 17, 948) {}

    virtual ~Object016d0b68();
};

/* "RagdollStartTask" (its creator FUN_00c3ba20) */
class Object016d0bb0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0bb0(const Name &name) : Object016c81c0(name, 0xff30ff20, 15, 949) {}

    virtual ~Object016d0bb0();
    /* slot 5 (FUN_013a4c60, leaf_013a5020.cpp) */
    void slot5();
};

/* "RagdollPrePhysicsTask" (its creator FUN_00c3bba0) */
class Object016d0bf8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0bf8(const Name &name) : Object016c81c0(name, 0xff30ff20, 15, 950) {}

    virtual ~Object016d0bf8();
    /* slot 5 (FUN_013a5020, leaf_013a5020.cpp) */
    void slot5();
};

/* "RagdollPostPhysicsTask" (its creator FUN_00c3bd20) */
class Object016d0c40 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0c40(const Name &name) : Object016c81c0(name, 0xff30ff20, 15, 951) {}

    virtual ~Object016d0c40();
    /* slot 5 (FUN_013a5200, leaf_013a5020.cpp) */
    void slot5();
};

/* "RBSnoopTickTask" (its creator FUN_00c3bea0) */
class Object016d0c88 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0c88(const Name &name) : Object016c81c0(name, 0xff902020, 0, 952) {}

    virtual ~Object016d0c88();
};

/* "RBSnoopPreProcessTask" (its creator FUN_00c3c020) */
class Object016d0cd0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0cd0(const Name &name) : Object016c81c0(name, 0xff902020, 0, 953) {}

    virtual ~Object016d0cd0();
};

/* "RBSnoopPostProcessTask" (its creator FUN_00c3c1a0) */
class Object016d0d18 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0d18(const Name &name) : Object016c81c0(name, 0xff902020, 0, 954) {}

    virtual ~Object016d0d18();
};

/* "PhysicsCharacterPreProcTask" (its creator FUN_00c3c320) */
class Object016d0d60 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0d60(const Name &name) : Object016c81c0(name, 0xfff433ff, 15, 955) {}

    virtual ~Object016d0d60();
};

/* "PhysicsBeginTask" (its creator FUN_00c3c4a0) */
class Object016d0da8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0da8(const Name &name) : Object016c81c0(name, 0xff902020, 15, 956) {}

    virtual ~Object016d0da8();
};

/* "PhysicsBeginPhaseTask" (its creator FUN_00c3c620) */
class Object016d0df0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0df0(const Name &name) : Object016c81c0(name, 0xff902020, 15, 957) {}

    virtual ~Object016d0df0();
};

/* "PhysicsUpdatePhaseTask" (its creator FUN_00c3c7a0) */
class Object016d0e38 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0e38(const Name &name) : Object016c81c0(name, 0xff902020, 15, 958) {}

    virtual ~Object016d0e38();
};

/* "PhysicsEndPhaseTask" (its creator FUN_00c3c920) */
class Object016d0e80 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0e80(const Name &name) : Object016c81c0(name, 0xff902020, 15, 959) {}

    virtual ~Object016d0e80();
};

/* "PhysicsBatchRaycastTask" (its creator FUN_00c3caa0) */
class Object016d0ec8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0ec8(const Name &name) : Object016c81c0(name, 0xff902020, 15, 960) {}

    virtual ~Object016d0ec8();
};

/* "PhysicsEndTask" (its creator FUN_00c3cc20) */
class Object016d0f10 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0f10(const Name &name) : Object016c81c0(name, 0xff902020, 15, 961) {}

    virtual ~Object016d0f10();
};

/* "PhysicsCharacterColliderFeedbackTask" (its creator FUN_00c3cda0) */
class Object016d0f58 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0f58(const Name &name) : Object016c81c0(name, 0xfff433ff, 15, 962) {}

    virtual ~Object016d0f58();
};

/* "PhysicsCharacterPostProcTask" (its creator FUN_00c3cf20) */
class Object016d0fa0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0fa0(const Name &name) : Object016c81c0(name, 0xfff433ff, 15, 963) {}

    virtual ~Object016d0fa0();
};

/* "ScriptMgrTask" (its creator FUN_00c3d0a0) */
class Object016d0fe8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d0fe8(const Name &name) : Object016c81c0(name, 0xff00ffff, 7, 964) {}

    virtual ~Object016d0fe8();
    /* slot 6 (0x16d1028): the script's "OnRestart" (leaf_013a66a0.cpp) */
    virtual int run(int argument, int resume);
};

/* "LuaTickTask" (its creator FUN_00c3d220) */
class Object016d1030 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1030(const Name &name) : Object016c81c0(name, 0xff00ffff, 7, 965) {}

    virtual ~Object016d1030();
    /* slot 5 (0x16d1068): the script's "Tick" (leaf_013a64a0.cpp) */
    virtual void slot5();
};

/* "ScriptMgrGcTask" (its creator FUN_00c3d3a0) */
class Object016d1078 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1078(const Name &name) : Object016c81c0(name, 0xff008b8b, 18, 966) {}

    virtual ~Object016d1078();
};

/* "SoundMgrPreTask" (its creator FUN_00c3d520) */
class Object016d10c0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d10c0(const Name &name) : Object016c81c0(name, 0xff0000ff, 10, 971) {}

    virtual ~Object016d10c0();
};

/* "SoundMgrTask" (its creator FUN_00c3d6a0) */
class Object016d1108 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1108(const Name &name) : Object016c81c0(name, 0xff0000ff, 10, 972) {}

    virtual ~Object016d1108();
};

/* "EditorTask" (its creator FUN_00c3d820) */
class Object016d1150 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1150(const Name &name) : Object016c81c0(name, 0xff808080, 6, 973) {}

    virtual ~Object016d1150();
};

/* "GatherSceneOnlyTask" (its creator FUN_00c3d9a0) */
class Object016d1198 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1198(const Name &name) : Object016c81c0(name, 0xfffaafbe, 23, 974) {}

    virtual ~Object016d1198();
};

/* "SceneCullTask" (its creator FUN_00c3db20) */
class Object016d11e0 : public Object016c81c0 /* derived name */
{
  public:
    Object016d11e0(const Name &name) : Object016c81c0(name, 0xfffaafbe, 23, 975) {}

    virtual ~Object016d11e0();
};

/* "PrepareSkinTask" (its creator FUN_00c3dca0) */
class Object016d1228 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1228(const Name &name) : Object016c81c0(name, 0xffdc143c, 24, 976) {}

    virtual ~Object016d1228();
};

/* "PrepareSceneTask" (its creator FUN_00c3de20) */
class Object016d1270 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1270(const Name &name) : Object016c81c0(name, 0xffff0000, 24, 977) {}

    virtual ~Object016d1270();
};

/* "PrepareMaterialTask" (its creator FUN_00c3dfa0) */
class Object016d12b8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d12b8(const Name &name) : Object016c81c0(name, 0xffff0000, 24, 978) {}

    virtual ~Object016d12b8();
};

/* "SceneDrawTask" (its creator FUN_00c3e120) */
class Object016d1300 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1300(const Name &name) : Object016c81c0(name, 0xffcd5c5c, 25, 979) {}

    virtual ~Object016d1300();
};

/* "ComputeFrameTask" (its creator FUN_00c3e2a0) */
class Object016d1348 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1348(const Name &name) : Object016c81c0(name, 0xffff3020, 25, 980) {}

    virtual ~Object016d1348();
};

/* "RenderFrameTask" (its creator FUN_00c3e420) */
class Object016d1390 : public Object016c81c0 /* derived name */
{
  public:
    Object016d1390(const Name &name) : Object016c81c0(name, 0xffff3020, 25, 981) {}

    virtual ~Object016d1390();
};

/* "FlipScreenTask" (its creator FUN_00c3e5a0) */
class Object016d13d8 : public Object016c81c0 /* derived name */
{
  public:
    Object016d13d8(const Name &name) : Object016c81c0(name, 0xff404040, 25, 982) {}

    virtual ~Object016d13d8();
};

#endif
