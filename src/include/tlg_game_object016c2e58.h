/* src/include/tlg_game_object016c2e58.h: the class whose vtable is at
 * 0x016c2e58 (game region; docs/TARGETS.md), registered as
 * "soldierA_slopeStand_Instance". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C2E58_H
#define TLG_GAME_OBJECT016C2E58_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint_chain.h"
#include "tlg_game_localframe.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_placeframe.h"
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
    u8 unknownf0[0x10];         /* +0xf0: not traced */
    Vector4Loop last; /* +0x100: the place before the walk's height is taken (0x128daa6) */
};

static_assert(sizeof(Foot016c2ed8) == 0x110, "Foot016c2ed8: 0x110 bytes");

/* derived names: what FUN_01282210 reads of the record at the model's +0x240, whose class is not
 * traced: the two words kept in the track (0x1282252) and three parts 0x38 bytes apart, each with
 * the float one of the track's shares is walked to (0x1282410, 0x1282470, 0x12824d0) */
struct Record01282210 { /* derived name */

    struct Part {    /* derived name */
        float share; /* +0x0 */
        u8 unknown4[0x34];
    };

    u8 unknown0[0x19c];
    WalkKinds01282252 kinds; /* +0x19c: the track's +0x74 */
    u8 unknown1a4[0x14];
    Part parts[3]; /* +0x1b8 */
};

/* derived names: the class whose vtable is at 0x016c2e58
 * (config/vtables.derived.base.txt, stored by FUN_01280e30), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01281820 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01280cd0 takes the
 * first type of the pair at 0x5ad8298 (0x1000 bytes). Its fields are traced
 * where its constructor, its destructor, FUN_01282210 and FUN_01287fd0 use
 * them. */
class Object016c2e58 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01280e30 (func_0128dc30.cpp, the unit whose VECTOR_W it reads) */
    Object016c2e58(const Name &name);
    virtual ~Object016c2e58();

    float landOffset() const /* derived name (0x128cf70's read of +0x1d8) */
    {
        return _ray_offs_land;
    }

    int isPoseDrawn() const /* derived name (0x1287535, 0x12876b5) */
    {
        return _disp_pose;
    }

  private:
    /* called by FUN_01287fd0 (0x1289d04) */
    void FUN_01282210(); /* derived name */

    /* derived name: the track's offset from the walk over the instance's period, as
     * Object016c0ed8's (0x1282261 to 0x1282300; in line in FUN_01287fd0 too, 0x1289dc6) */
    void offsetByWalk();

    /* derived name: the slope's step, in line in FUN_01282210 (0x1285b62 to 0x1286671) */
    void raiseSlope();

    /* derived name: how far the track moves over the slope and which side its last point lies on
     * (func_0128dc30.cpp; 0x12835b4 to 0x1283ae8) */
    void sidesOfWay(const Frame016c1128 &slope, float &share, float &behind, float &ahead);

    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int _disp_param_2d;         /* +0x1c0 */
    int _disp_raycast;          /* +0x1c4 */
    int _disp_contactPoint;     /* +0x1c8 */
    int _disp_footPlane;        /* +0x1cc */
    int _disp_pose;             /* +0x1d0 */
    int _disp_axis;             /* +0x1d4 */
    float _ray_offs_land;       /* +0x1d8 */
    float _ray_length_stand_P;  /* +0x1dc */
    float _ray_length_stand_M;  /* +0x1e0 */
    float _ray_length_run_P;    /* +0x1e4 */
    float _ray_length_run_M;    /* +0x1e8 */
    float _ray_length_land_P;   /* +0x1ec */
    float _ray_length_land_M;   /* +0x1f0 */
    Name name1f4;               /* +0x1f4: set by the constructor, released by the destructor */
    bool unknown1f8;            /* +0x1f8: false from the constructor; not traced */
    int unknown1fc;             /* +0x1fc: -1 from the constructor; not traced */
    int unknown200;             /* +0x200: -1 from the constructor; not traced */
    int active204;              /* +0x204: cleared by the destructor where it is set */
    int unknown208;             /* +0x208: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x210: the array this object is entered in, or null */
    void *unknown218;           /* +0x218: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x220: a counted reference */
    void *unknown228;                       /* +0x228: null from the constructor; not traced */
    void *unknown230;                       /* +0x230: null from the constructor; not traced */
    u8 unknown238[0x8];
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

/* derived name: a joint taken out of one frame, moved up and down and placed in another
 * (0x1285861 to 0x1285b3e in FUN_01282210, its frame at 0x1f0) */
inline Frame016c1128 carried(const Frame016c1128 &joint, const Frame016c1128 &from,
                             const Frame016c1128 &into, float raised, float drop)
{
    Frame016c1128 moved(joint);
    moved = underRotation(offsetFrom(moved, from.unknown0), from.unknown10);
    moved.unknown0.y += raised - drop; /* 0x12859a4 to 0x12859bf */
    place(moved, into, moved);
    return moved;
}

#endif
