/* src/include/tlg_game_gamecamera.h: GameCamera, the class whose vtable is
 * at 0x16abfe8 (game region; docs/TARGETS.md). The class name is a fact (the
 * string below); every other name here is derived. */
#ifndef TLG_GAME_GAMECAMERA_H
#define TLG_GAME_GAMECAMERA_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object016ac060.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object016cb428.h"
#include "tlg_game_table01352a50.h"
#include "tlg_math.h"

/* derived names: the classes of the objects the arrays at +0x2190, +0x21a8
 * and +0x21d0 of GameCamera hold (the registration's "GcObjectVolume", a
 * Volume and so an Entity, the scene node: FUN_00638080 reads its parent at
 * +0x38; "GcPath"; "CameraNoticeParam"), over the root: the
 * destructor tears the three arrays down in line, each an instantiation of
 * its own, where the arrays of references to the root call theirs
 * (0x134f620) */
class Item016abfe8_2190 : public Object016b85e0 /* derived name */
{
};

class Item016abfe8_21a8 : public Object016b9108 /* derived name */
{
};

/* derived names: a notice: its name at +0x13c, its state at +0x144 (set to
 * 2 by FUN_00655080 for the current notice not yet shown) */
class Item016abfe8_21d0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x118];
    Name name13c; /* +0x13c */
    u8 unknown140[0x4];
    int state144; /* +0x144 */
};

/* derived names: two vectors cleared and 1 after them, 0x30 bytes: two of
 * them in a row at +0x2240 and at +0x29c0 of GameCamera (`vmovups [rbx+0x2240],
 * ymm3; mov dword [rbx+0x2260], 0x3f800000` at 0x633b5f) */
struct Frame0063399a { /* derived name */

    Frame0063399a()
        : unknown0(0.0f, 0.0f, 0.0f, 0.0f), unknown10(0.0f, 0.0f, 0.0f, 0.0f), unknown20(1.0f)
    {
    }

    Float4A unknown0;  /* +0x0: the rod's two angles in radians in x and y (FUN_00638080) */
    Float4A unknown10; /* +0x10: the rod's root (FUN_0063a7c0) */
    float unknown20;   /* +0x20 */
    u8 unknown24[0xc];
};

/* derived names: what GameCamera turns to (FUN_00645d80 keeps them): five
 * pointers and an array of them; the pointers are compared with nodes
 * (0x6461b4, 0x64665f), the elements are eight bytes (the alignment passed
 * at 0x6121bd) and nothing is counted */
struct Targets00645d80 { /* derived name */

    Targets00645d80() : unknown0(0), unknown8(0), unknown10(0), unknown18(0), unknown20(0) {}

    /* let go: the five cleared, then the array emptied with its block given
     * back through the owner its header names (0x61215c to 0x6121ea) */
    void clear() /* derived name */
    {
        unknown0 = 0;
        unknown8 = 0;
        unknown10 = 0;
        unknown18 = 0;
        unknown20 = 0;
        nodes.clearOwned();
    }

    Object016b85e0 *unknown0;              /* +0x0 */
    Object016b85e0 *unknown8;              /* +0x8 */
    Object016b85e0 *unknown10;             /* +0x10 */
    Object016b85e0 *unknown18;             /* +0x18 */
    Object016b85e0 *unknown20;             /* +0x20 */
    Array01343a80<Object016b85e0 *> nodes; /* +0x28 */
};

/* GameCamera: the class whose vtable is at 0x16abfe8
 * (config/vtables.derived.base.txt, stored by FUN_006339a0 FUN_00634720),
 * derived from Object016c7d08 (its complete destructor FUN_00634720 ends
 * `jmp 0xafd410`), 0x5040 bytes (`mov edi, 0x5040` before operator new in
 * its creator FUN_00628560, which calls the constructor FUN_006339a0: the
 * constructor stores this vtable at +0x0 after Object016c7d08's constructor,
 * 0xafd2e0). Its name is the destructor's: it logs
 * "GameCamera(%s)::Term\n" (the string at 0x158aad5) with the object's
 * name. The member names are derived. The fields are traced where that destructor tears them
 * down, the last first, after FUN_00635fb0 and the log; the rest is not
 * traced. FUN_006355f0, slot 1, is the deleting destructor. The executable
 * registers the type "GameCamera" (FUN_006286c0 at 0x6337eb: the global
 * D_580f6b8, 0x5040 bytes, parent "BaseCamera" of 0x60); the members named
 * in quotes are that registration's fields, facts. Its "rayDispFlags_0" and
 * "rayDispFlags_1" (+0x38, +0x3c, unsigned) fall in Object016c7d08's view
 * (its `unknown38`), which is that header's. */
class GameCamera : public Object016c7d08
{
  public:
    /* FUN_006339a0: Object016c7d08's constructor with index 0, the fields
     * in their order ("Default" at +0x68, the unit's VECTOR_W copied into
     * eighteen vectors and VECTOR_Z into one), then slot 5 tail-called */
    GameCamera(const Name &name);
    virtual ~GameCamera();

    virtual void Init(); /* slot 5: FUN_00635610; not traced */

    /* FUN_00635fb0, slot 6: the camera's component taken out of the
     * cameras' node, seven references emptied, the buckets cleared */
    virtual void slot6();

    virtual void slot7(const Source0061aeb0 *source); /* FUN_006364e0; not traced */

    /* FUN_00654580: the soldiers' share (func_00654910.cpp) */
    void FUN_00654580();

    /* FUN_00638080, slot 8: the update (leaf_00638080.cpp); the source
     * is not read */
    virtual void slot8(const Source0061aeb0 *source);

    /* slot 9 is FUN_00639e60, not declared here; slot 10 FUN_00639e80
     * (leaf_00639e80.cpp, a view of its own) */
    virtual void slot10(const Source0061aeb0 *source);
    virtual void slot11(Object016b85e0 *node); /* 0x1af750: empty */

    /* FUN_0063a7c0, slot 12: the debug drawing (func_00640dc0.cpp: its
     * VECTOR_Z is that file's) */
    virtual void slot12();

    /* derived name: the targets let go and the manager's depth of field
     * taken, read as four floats (`vmovups` at 0x6121ee; in line in
     * FUN_00611fe0) */
    void clearTargets()
    {
        targets2a60.clear();
        const Float4Data &dof = cameras28->sysDof;
        unknown2400.set(dof.x, dof.y, dof.z, dof.w);
    }

    /* the cameras' record's DebugGeometry of an index (0 or 1), none
     * without a record: the record read once for it (cameras()) */
    Object016a76f8 *debugGeometry(int index) const /* derived name */
    {
        Cameras057c9390 *record = cameras();
        return record ? record->geometries1120[index].get() : 0;
    }

    /* the update's steps (FUN_00638080), not traced */
    void FUN_00638470();
    void FUN_00639070();
    void FUN_00639490();
    void FUN_0064a1f0();
    void FUN_006551f0();

  public:
    Ref00503fb0<Object059453d8>
        reference60; /* +0x60: bit 0 of its flags asks for the head joint (FUN_0067eb60) */
    Name name68;     /* +0x68: FUN_00641e40 compares it */
    Name name6c;     /* +0x6c */
    Name name70;     /* +0x70 */
    Name name74;     /* +0x74 */
    Ref00503fb0<Object016ac060> reference78; /* +0x78: a "GameCameraParam" */
    Ref00503fb0<Object016ac060> reference80; /* +0x80: a "GameCameraParam" */
    Ref00503fb0<Object016ac060> reference88; /* +0x88: a "GameCameraParam" */
    Ref00503fb0<Object016ac060> reference90; /* +0x90: a "GameCameraParam" */
    Ref00503fb0<Object016ac060> reference98; /* +0x98: a "GameCameraParam" */
    Ref00503fb0<Object016ac060> referencea0; /* +0xa0: a "GameCameraParam" */
    Ref00503fb0<Object016ac060> referencea8; /* +0xa8: a "GameCameraParam" */
    u8 unknownb0[0x8];
    NameTable<TableEntry01352a50, 1024> tableb8; /* +0xb8 */
    /* +0x20d8 to +0x2168: the groups of the current parameters
     * (FUN_00638080), one pointer each */
    GameCameraParamBase *base;                               /* +0x20d8 */
    GameCameraParamRod *rod;                                 /* +0x20e0 */
    GameCameraParamTight *tight;                             /* +0x20e8 */
    GameCameraParamGaze *gaze;                               /* +0x20f0 */
    GameCameraParamKey *key;                                 /* +0x20f8 */
    GameCameraParamTarget *target;                           /* +0x2100 */
    GameCameraParamMoveVec *moveVec;                         /* +0x2108 */
    GameCameraParamAutoAvoid *autoAvoid;                     /* +0x2110 */
    GameCameraParamObjAvoid *objAvoid;                       /* +0x2118 */
    GameCameraParamPreAvoid *preAvoid;                       /* +0x2120 */
    GameCameraParamNarrowAvoid *narrowAvoid;                 /* +0x2128 */
    GameCameraParamPreShorten *preShorten;                   /* +0x2130 */
    GameCameraParamCamBackAway *camBackAway;                 /* +0x2138 */
    GameCameraParamCamSurface *camSurface;                   /* +0x2140 */
    GameCameraParamNotice *notice;                           /* +0x2148 */
    GameCameraParamObjSensor *objSensor;                     /* +0x2150 */
    GameCameraParamNearCondor *nearCondor;                   /* +0x2158 */
    GameCameraParamNearSoldier *nearSoldier;                 /* +0x2160 */
    GameCameraParamWipe *wipe;                               /* +0x2168 */
    Ref00503fb0<Object016b9108> reference2170;               /* +0x2170 */
    Name name2178;                                           /* +0x2178 */
    Name name217c;                                           /* +0x217c */
    Name name2180;                                           /* +0x2180 */
    int unknown2184;                                         /* +0x2184 */
    Ref00503fb0<Object016b9108> reference2188;               /* +0x2188 */
    Array01343a80<Ref00503fb0<Item016abfe8_2190>> items2190; /* +0x2190 */
    Array01343a80<Ref00503fb0<Item016abfe8_21a8>> items21a8; /* +0x21a8 */
    void *unknown21c0;                                       /* +0x21c0 */
    Name name21c8;                                           /* +0x21c8 */
    u8 unknown21cc[0x4];
    Array01343a80<Ref00503fb0<Item016abfe8_21d0>> items21d0; /* +0x21d0 */
    Name name21e8;                                           /* +0x21e8 */
    u8 unknown21ec[0x4];
    Ref00503fb0<Object016b9108> reference21f0; /* +0x21f0 */
    int forceClip;                             /* +0x21f8: registered */
    u32 funcFlags;                             /* +0x21fc: registered; 231 */
    u32 cancelFlags;                           /* +0x2200: registered */
    u32 dispFlags;                             /* +0x2204: registered; 3 */
    u32 sphereDispFlags;                       /* +0x2208: registered */
    u8 unknown220c[0x24];
    float unknown2230; /* +0x2230: 1, or eased to 0, 0.6 or 1 (FUN_0063a7c0) */
    int unknown2234;   /* +0x2234 */
    u8 unknown2238[0x8];
    Frame0063399a frame2240; /* +0x2240 */
    Frame0063399a frame2270; /* +0x2270 */
    int unknown22a0;         /* +0x22a0 */
    u8 unknown22a4[0xc];
    float unknown22b0[8]; /* +0x22b0: the first four the camera's point (FUN_0067eb60) */
    Float4A rotation22d0; /* +0x22d0: the camera's rotation (FUN_0067eb60) */
    Ref00503fb0<Object016b85e0> reference22e0; /* +0x22e0: the node FUN_0067ed00 follows */
    u8 unknown22e8[0x8];
    float unknown22f0[8]; /* +0x22f0 */
    u8 unknown2310[0x10];
    Quaternion rotation2320; /* +0x2320: the rotation whose z axis FUN_0067efd0 keeps at +0x2490 */
    u8 unknown2330[0x4];
    int unknown2334;         /* +0x2334: set once FUN_0067ed00 has read the joint */
    float approachHeadRatio; /* +0x2338: registered */
    u8 unknown233c[0x4];
    float unknown2340[20]; /* +0x2340 */
    Float4 unknown2390;    /* +0x2390: VECTOR_W */
    Float4 unknown23a0;    /* +0x23a0: VECTOR_W */
    Float4 unknown23b0;    /* +0x23b0 */
    Float4 unknown23c0;    /* +0x23c0: VECTOR_Z */
    Float4 unknown23d0;    /* +0x23d0 */
    u8 unknown23e0[0x20];
    Float4A unknown2400; /* +0x2400: VECTOR_W; the manager's "sysDof" (0x6121f6) */
    float fov2410;       /* +0x2410: 70 */
    /* +0x2414 to +0x2473: a zero block, written member by member (the
     * base's memset of it follows +0x2488: MemCpyOpt built it from scalar
     * stores); from +0x241c the registered fields, each "status" word with
     * its "Last" and "Full" */
    float unknown2414;      /* +0x2414 */
    float unknown2418;      /* +0x2418 */
    float inputDeniedTimer; /* +0x241c: registered */
    u32 status;             /* +0x2420: registered */
    u32 statusLast;         /* +0x2424: registered */
    u32 statusFull;         /* +0x2428: registered */
    u32 unknown242c;        /* +0x242c */
    u32 statusRod;          /* +0x2430: registered */
    u32 statusRodLast;      /* +0x2434: registered */
    u32 statusRodFull;      /* +0x2438: registered */
    u32 unknown243c;        /* +0x243c */
    u32 statusHit;          /* +0x2440: registered */
    u32 statusHitLast;      /* +0x2444: registered */
    u32 statusHitFull;      /* +0x2448: registered */
    u32 unknown244c;        /* +0x244c */
    u32 statusWipe;         /* +0x2450: registered */
    u32 statusWipeLast;     /* +0x2454: registered */
    u32 statusWipeFull;     /* +0x2458: registered */
    u32 unknown245c;        /* +0x245c */
    u32 statusExt;          /* +0x2460: registered */
    u32 statusExtLast;      /* +0x2464: registered */
    u32 statusExtFull;      /* +0x2468: registered */
    u32 unknown246c;        /* +0x246c */
    u32 error;              /* +0x2470: registered */
    u32 errorLast;          /* +0x2474: the error of the last update (FUN_00638080) */
    u8 unknown2478[0x8];
    int unknown2480;       /* +0x2480 */
    int unknown2484;       /* +0x2484 */
    int unknown2488;       /* +0x2488 */
    float unknown248c;     /* +0x248c: 1 */
    Float4 forward2490;    /* +0x2490: the z axis of +0x2320, w 1 (FUN_0067efd0) */
    float unknown24a0[28]; /* +0x24a0 */
    u8 unknown2510[0x10];
    int unknown2520;   /* +0x2520 */
    int unknown2524;   /* +0x2524 */
    int unknown2528;   /* +0x2528 */
    int unknown252c;   /* +0x252c */
    int unknown2530;   /* +0x2530: 231 */
    int unknown2534;   /* +0x2534 */
    int unknown2538;   /* +0x2538: 3 */
    float unknown253c; /* +0x253c: 1 */
    int unknown2540;   /* +0x2540 */
    int unknown2544;   /* +0x2544 */
    u8 unknown2548[0x3c];
    float unknown2584[7]; /* +0x2584 */
    u8 unknown25a0[0x10];
    float unknown25b0[8]; /* +0x25b0 */
    float unknown25d0;    /* +0x25d0: 1 */
    u8 unknown25d4[0xc];
    int unknown25e0; /* +0x25e0 */
    int unknown25e4; /* +0x25e4 */
    u8 unknown25e8[0x8];
    Float4 unknown25f0; /* +0x25f0: (0, 0, 0, 1) */
    /* +0x2600 to +0x2633: made VECTOR_W, VECTOR_W and zeros, then the
     * soldiers' share added up and divided by their count (FUN_00654580) */
    Float4 unknown2600; /* +0x2600 */
    Float4 unknown2610; /* +0x2610 */
    float unknown2620;  /* +0x2620: the soldiers' shares of the weight */
    float unknown2624;  /* +0x2624 */
    float unknown2628;  /* +0x2628 */
    float angle262c;    /* +0x262c: in radians */
    float angle2630;    /* +0x2630: in radians */
    float unknown2634;  /* +0x2634 */
    u8 unknown2638[0x14];
    int unknown264c; /* +0x264c */
    int unknown2650; /* +0x2650 */
    int unknown2654; /* +0x2654 */
    u8 unknown2658[0x14];
    float unknown266c[7]; /* +0x266c */
    u8 unknown2688[0x8];
    int unknown2690;   /* +0x2690 */
    int unknown2694;   /* +0x2694 */
    int unknown2698;   /* +0x2698 */
    float unknown269c; /* +0x269c: 1 */
    int unknown26a0;   /* +0x26a0 */
    u8 unknown26a4[0xc];
    Float4 unknown26b0; /* +0x26b0: (0, 0, 0, 1) */
    int unknown26c0;    /* +0x26c0 */
    u8 unknown26c4[0xc];
    Float4 unknown26d0; /* +0x26d0: (0, 0, 0, 1) */
    u8 unknown26e0[0x4];
    float unknown26e4; /* +0x26e4 */
    float unknown26e8; /* +0x26e8 */
    float unknown26ec; /* +0x26ec: 5 */
    float unknown26f0; /* +0x26f0 */
    float unknown26f4; /* +0x26f4 */
    float unknown26f8; /* +0x26f8 */
    float unknown26fc; /* +0x26fc: 1 */
    float unknown2700; /* +0x2700 */
    int unknown2704;   /* +0x2704 */
    u8 unknown2708[0x4];
    int unknown270c; /* +0x270c */
    int unknown2710; /* +0x2710 */
    int unknown2714; /* +0x2714: 1 */
    u8 unknown2718[0x8];
    float unknown2720[8]; /* +0x2720 */
    u8 unknown2740[0x4];
    int unknown2744[3];                        /* +0x2744 */
    Ref00503fb0<Object016b9108> reference2750; /* +0x2750 */
    int unknown2758;                           /* +0x2758 */
    u8 unknown275c[0x4];
    Ref00503fb0<Object016b9108> reference2760; /* +0x2760 */
    int unknown2768;                           /* +0x2768 */
    u8 unknown276c[0x4];
    Ref00503fb0<Object016b9108> reference2770; /* +0x2770 */
    u8 unknown2778[0x8];
    float unknown2780[32]; /* +0x2780 */
    Float4 unknown2800;    /* +0x2800 */
    u8 unknown2810[0x10];
    Object016cb3e8 object2820; /* +0x2820 */
    Float4 unknown28a0;        /* +0x28a0: (0, 5, 1, 1) */
    int unknown28b0;           /* +0x28b0 */
    float unknown28b4;         /* +0x28b4: -90 */
    float unknown28b8;         /* +0x28b8: 90 */
    int unknown28bc;           /* +0x28bc: 3 */
    Float4 unknown28c0;        /* +0x28c0 */
    int unknown28d0;           /* +0x28d0 */
    int unknown28d4;           /* +0x28d4: 3 */
    float unknown28d8[4];      /* +0x28d8 */
    int unknown28e8;           /* +0x28e8 */
    u8 unknown28ec[0x4];
    float unknown28f0[12];                     /* +0x28f0 */
    Ref00503fb0<Object016b9108> reference2920; /* +0x2920 */
    u8 unknown2928[0x8];
    Object016cb3e8 object2930; /* +0x2930 */
    u8 unknown29b0[0x10];
    Frame0063399a frame29c0; /* +0x29c0 */
    Frame0063399a frame29f0; /* +0x29f0 */
    Float4 unknown2a20;      /* +0x2a20: (0, 0, 0, 1) */
    float unknown2a30[7];    /* +0x2a30 */
    float unknown2a4c;       /* +0x2a4c: 0.1 */
    float unknown2a50;       /* +0x2a50: 0.5 */
    float unknown2a54;       /* +0x2a54: 0.25 */
    u8 unknown2a58[0x8];
    Targets00645d80 targets2a60; /* +0x2a60 */
    void *unknown2aa0;           /* +0x2aa0 */
    u8 unknown2aa8[0x18];
    Object016cb3e8 object2ac0;     /* +0x2ac0 */
    Object016cb408 object2b40;     /* +0x2b40 */
    Object016cb428 object2bc0;     /* +0x2bc0 */
    Object016cb3e8 object2c40;     /* +0x2c40 */
    Object016cb408 object2cc0;     /* +0x2cc0 */
    Object016cb428 object2d40;     /* +0x2d40 */
    Object016cb448 objects2dc0[5]; /* +0x2dc0 */
    Object016cb3e8 object3040;     /* +0x3040 */
    Object016cb448 object30c0;     /* +0x30c0 */
    Object016cb3e8 object3140;     /* +0x3140 */
    float unknown31c0[4];          /* +0x31c0 */
    int unknown31d0;               /* +0x31d0 */
    u8 unknown31d4[0x4];
    float unknown31d8;              /* +0x31d8: FUN_00654580 takes it off the weight */
    Object016cb358 objects31e0[15]; /* +0x31e0 */
    Name name4ef0;                  /* +0x4ef0 */
    u8 unknown4ef4[0x8];
    float rodEulerDeg[2]; /* +0x4efc: registered (two floats) */
    float rodLength;      /* +0x4f04: registered */
    /* +0x4f08, +0x4f10: the cameras' two "DebugGeometry" objects while bit 1
     * of the registered "cmnFlags" (+0x34) is set (FUN_00638080) */
    Object016a76f8 *geometries4f08[2];
    Array01343a80<u32> values4f18; /* +0x4f18 */
    u8 unknown4f30[0x10];
    Float4 unknown4f40[15]; /* +0x4f40: VECTOR_W each */
    u8 unknown5030[0x4];
    float dbgF32;    /* +0x5034: registered */
    int unknown5038; /* +0x5038: FUN_00645010 sets it with +0x503c */
    int unknown503c; /* +0x503c */
};

static_assert(__builtin_offsetof(GameCamera, approachHeadRatio) == 0x2338 &&
                  __builtin_offsetof(GameCamera, inputDeniedTimer) == 0x241c &&
                  __builtin_offsetof(GameCamera, status) == 0x2420 &&
                  __builtin_offsetof(GameCamera, statusRod) == 0x2430 &&
                  __builtin_offsetof(GameCamera, statusExtFull) == 0x2468 &&
                  __builtin_offsetof(GameCamera, error) == 0x2470 &&
                  __builtin_offsetof(GameCamera, unknown2480) == 0x2480 &&
                  __builtin_offsetof(GameCamera, rodEulerDeg) == 0x4efc &&
                  __builtin_offsetof(GameCamera, rodLength) == 0x4f04 &&
                  __builtin_offsetof(GameCamera, values4f18) == 0x4f18 &&
                  __builtin_offsetof(GameCamera, dbgF32) == 0x5034 && sizeof(GameCamera) == 0x5040,
              "GameCamera's registered offsets and size");

#endif
