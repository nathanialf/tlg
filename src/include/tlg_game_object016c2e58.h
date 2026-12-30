/* src/include/tlg_game_object016c2e58.h: the class whose vtable is at
 * 0x016c2e58 (game region; docs/TARGETS.md), registered as
 * "soldierA_slopeStand_Instance". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C2E58_H
#define TLG_GAME_OBJECT016C2E58_H

#include "tlg_game_fade013d2490.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint_chain.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016c0ed8.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_vector00fdab40.h"

/* derived name: the frame record of func_0128dc30.cpp
 * (tlg_game_frames013fb310.h), its frames made with that file's VECTOR_W by
 * its constructor FUN_01485320 */
struct FrameRecord0128dc30 : FrameRecord013ef6b0 { /* derived name */
    FrameRecord0128dc30();
};

/* derived names: the 0x110-byte element of the array at +0xa70, its vtable at
 * 0x16c2ed8 (two from FUN_01287fd0, 0x1288b4c): Foot016c0f58
 * (tlg_game_object016c0ed8.h) for this model, the same fields at the same
 * places */
struct Foot016c2ed8 { /* derived name */

    /* in line where FUN_01287fd0 makes the two feet (0x1288b3a to 0x1288c4a) */
    Foot016c2ed8()
        : track(0), axis(_mm_setzero_ps()), unknown40(_mm_setzero_ps()), unknown50(0.0f),
          upright(0.0f), place(_mm_setzero_ps()), normal(loopLanes(VECTOR_Y)), walkedHeight(0.0f),
          walked(loopLanes(VECTOR_Y)), isLimited(0), unknownf0(0.0f), unknownf4(0.0f),
          last(_mm_setzero_ps())
    {
    }

    /* slot 0: the foot set from a frame (leaf_0128cf70.cpp) */
    virtual void FUN_0128cf70(Frame016c1128 source, const Entry01288cff *target, int kind);

    /* slot 1: one step of the foot (func_0128dc30.cpp) */
    virtual void FUN_0128d040();

    /* derived names: Foot016c0f58's: the normal's angle from the axis and the axis that turns it
     * back (0x128d5fd to 0x128d694, the axis's own reads from 0x128d6a6) */
    float degreesFromAxis() const;
    Float4A axisOfReturn() const;

    const Track016d7a88 *track; /* +0x8 */
    Frame016c1128 frame;        /* +0x10 */
    Vector4Loop axis;           /* +0x30: the rotation's y axis (FUN_0128cf70) */
    Vector4Loop unknown40;      /* +0x40: not traced */
    float unknown50;            /* +0x50: not traced */
    float upright;              /* +0x54: the share of the way back to the axis */
    Vector4Loop place;          /* +0x60: its y the height walked to */
    Vector4Loop normal;         /* +0x70 */
    float walkedHeight;         /* +0x80: walked by FUN_0128e1e0 (0x128da96) */
    Vector4Loop walked;         /* +0x90: walked by FUN_0128e2b0 (0x128dacc) */
    int isLimited;              /* +0xa0: the normal held to the axis */
    Frame016c1128 frames[2];    /* +0xb0: not traced */
    float unknownf0;            /* +0xf0: zero from the constructor (0x1288c24) */
    float unknownf4;            /* +0xf4: the same (0x1288c2f) */
    u8 unknownf8[0x8];          /* +0xf8: not traced */
    Vector4Loop last; /* +0x100: the place before the walk's height is taken (0x128daa6) */
};

static_assert(sizeof(Foot016c2ed8) == 0x110, "Foot016c2ed8: 0x110 bytes");

/* derived names: the model's owner, kept at +0x240 too (0x12885f5), as far as FUN_01282210 and
 * FUN_01287fd0 read it: a bone, the two words kept in the track (0x1282252), whether the bones are
 * left where they are (0x1289e50) and three parts 0x38 bytes apart, each with
 * the float one of the track's shares is walked to (0x1282410, 0x1282470, 0x12824d0) */
struct Record01282210 : Owner00f707b0 { /* derived name */

    struct Part {    /* derived name */
        float share; /* +0x0 */
        u8 unknown4[0x34];
    };

    u8 unknown190[0x8];
    int unknown198;          /* +0x198: a bone (0x1289e8e) */
    WalkKinds01282252 kinds; /* +0x19c: the track's +0x74 */
    u8 unknown1a4[0x10];
    int unknown1b4; /* +0x1b4 */
    Part parts[3];  /* +0x1b8 */
};

/* derived names: the class whose vtable is at 0x016c2e58
 * (config/vtables.derived.base.txt, stored by FUN_01280e30), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01281820 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01280cd0 takes the
 * first type of the pair at 0x5ad8298 (0x1000 bytes). Its fields are traced
 * where its constructor, its destructor, FUN_01282210 and FUN_01287fd0 use
 * them. */
class Object016c2e58 : public FadeModelBase013d4610 /* derived name */
{
  public:
    /* FUN_01280e30 (func_0128dc30.cpp, the unit whose VECTOR_W it reads) */
    Object016c2e58(const Name &name);
    virtual ~Object016c2e58();

    /* derived name: one of the type made under no name (0x1288059 to 0x1288083;
     * func_0128dc30.cpp) */
    static Object016c2e58 *newInstance();

    float landOffset() const /* derived name (0x128cf70's read of +0x1d8) */
    {
        return _ray_offs_land;
    }

    int isPoseDrawn() const /* derived name (0x1287535, 0x12876b5) */
    {
        return _disp_pose;
    }

    /* derived name: the instance's step in a pass, in line in its maker's slot 5
     * (FUN_01287fd0; func_0128dc30.cpp) */
    void run(Context016b4560 *context);

  private:
    /* derived names: parts of the step, as Object016c0ed8's */
    void bindTo(Object016b85e0 *node);
    void readRate();
    void setUp();

    /* called by FUN_01287fd0 (0x1289d04) */
    void FUN_01282210(); /* derived name */

    /* derived name: the track's offset from the walk over the instance's period, as
     * Object016c0ed8's (0x1282261 to 0x1282300; in line in FUN_01287fd0 too, 0x1289dc6) */
    void offsetByWalk();

    /* derived name: the slope's step, in line in FUN_01282210 (0x1285b62 to 0x1286671) */
    void raiseSlope();

    /* derived name: how far the track moves over the slope and which side its last point lies on,
     * the track's own shares walked there (func_0128dc30.cpp; 0x12835b4 to 0x1283be5) */
    void sidesOfWay(const Frame016c1128 &slope);

    /* +0x194: in the tail padding of Object013cd320; zero from the constructor */
    struct Head { /* derived name */
        u8 unknown194[0x18];
        int unknown1ac; /* +0x1ac: with it the step is not taken (0x1288628) */
        int rate1b0;    /* +0x1b0: derived names, the rate's two words (0x12886bf, 0x1288705) */
        int rate1b4;    /* +0x1b4 */
    } unknown194;

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int _disp_param_2d;        /* +0x1c0 */
    int _disp_raycast;         /* +0x1c4 */
    int _disp_contactPoint;    /* +0x1c8 */
    int _disp_footPlane;       /* +0x1cc */
    int _disp_pose;            /* +0x1d0 */
    int _disp_axis;            /* +0x1d4 */
    float _ray_offs_land;      /* +0x1d8 */
    float _ray_length_stand_P; /* +0x1dc */
    float _ray_length_stand_M; /* +0x1e0 */
    float _ray_length_run_P;   /* +0x1e4 */
    float _ray_length_run_M;   /* +0x1e8 */
    float _ray_length_land_P;  /* +0x1ec */
    float _ray_length_land_M;  /* +0x1f0 */
    Name name1f4;              /* +0x1f4: set by the constructor, released by the destructor */
    bool unknown1f8;           /* +0x1f8: false from the constructor; not traced */
    int unknown1fc;            /* +0x1fc: -1 from the constructor; not traced */
    int unknown200;            /* +0x200: -1 from the constructor; not traced */
    int active204;             /* +0x204: cleared by the destructor where it is set */
    int unknown208;            /* +0x208: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x210: the array this object is entered in, or null */
    void *unknown218;           /* +0x218: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x220: a counted reference */

  private:
    void *unknown228;                 /* +0x228: the context's node (0x12883e4) */
    void *unknown230;                 /* +0x230: null from the constructor; not traced */
    Owner00f707b0 *unknown238;        /* +0x238: the owner (0x12885ee) */
    const Record01282210 *unknown240; /* +0x240 */
    u8 unknown248[0x8];
    Track016d7a88 track250;                  /* +0x250 */
    Array01343a80<Foot016c2ed8> feeta70;     /* +0xa70: two from FUN_01287fd0 */
    SlopeOf01281273<Track016d7a88> slopea90; /* +0xa90 */
    FrameRecord0128dc30 recordb40;           /* +0xb40 */
    FrameRecord0128dc30 recordbb0;           /* +0xbb0 */
    Array01343a80<Entry01288cff> entriesc20; /* +0xc20: two from FUN_01287fd0 */
    Object016d79a8 trackc40;                 /* +0xc40 */
    Track016d79e8 trackd30;                  /* +0xd30 */
    Track016d79e8 tracke70;                  /* +0xe70 */
    /* +0xfb0, +0xfc8: a bone's index and a frame for each, pushed together by
     * FUN_01287fd0 (0x1289b6a, 0x1289caa) */
    Array01343a80<s16> bonesfb0;
    Array01343a80<Frame016c1128> framesfc8;
    Frame016c1128 framefe0; /* +0xfe0 */
};

static_assert(sizeof(Object016c2e58) == 0x1000, "Object016c2e58: the registered 0x1000 bytes");

#endif
