/* src/include/tlg_game_object016c0ed8.h: the class whose vtable is at
 * 0x016c0ed8 (game region; docs/TARGETS.md), registered as
 * "boyA_slopeStand_Instance". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C0ED8_H
#define TLG_GAME_OBJECT016C0ED8_H

#include "tlg_game_fade013d2490.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_collection012ec7e0.h"
#include "tlg_game_condorpavariableext.h"
#include "tlg_game_fademodel01052d30.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint_chain.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_vector00fdab40.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived name: the frame record of func_01046bb0.cpp
 * (tlg_game_frames013fb310.h), its frames made with that file's VECTOR_W by
 * its constructor FUN_013f3d10 */
struct FrameRecord01046bb0 : FrameRecord013ef6b0 { /* derived name */
    FrameRecord01046bb0();
};

/* derived name: a constant's four lanes by value as the walk's vector: the constant is copied first,
 * so both its 64-bit halves are read ahead of the four 32-bit stores, as setLanes()
 * (tlg_game_rotation.h): `mov rdi, [Y]; mov rbx, [Y+8]; mov [rdx+rsi+0x70], edi; shr rdi, 0x20; ...`
 * at 0x1036418 and again at 0x1036449 */
inline Vector4Loop loopLanes(const Vector4 &src) /* derived name */
{
    const Float4A value(src);
    return Vector4Loop(value.x, value.y, value.z, value.w);
}

/* derived names: the 0x110-byte element of the array at +0xa90, its vtable at
 * 0x16c0f58: two made by FUN_01035ba0 (0x10363d0 to 0x10364e0), which clears
 * every field from +0x8 on but the rotations (VECTOR_W) and the two directions
 * at +0x70 and +0x90 (VECTOR_Y, copied lane by lane). */
struct Foot016c0f58 { /* derived name */

    /* in line where FUN_01035ba0 makes the two feet (0x10363e2 to 0x10364d0): everything zero, the
     * rotations the unit's w axis, the ground's normal and the one walked its y axis */
    Foot016c0f58()
        : track(0), axis(_mm_setzero_ps()), unknown40(_mm_setzero_ps()), height(0.0f),
          upright(0.0f), place(_mm_setzero_ps()), normal(loopLanes(VECTOR_Y)), walkedHeight(0.0f),
          walked(loopLanes(VECTOR_Y)), isLimited(0), lowest(0.0f), lowestShare(0.0f),
          last(_mm_setzero_ps())
    {
    }

    /* slot 0: the frame and its rotation's y axis (leaf_01045f00.cpp) */
    virtual void FUN_01045f00(const Frame016c1128 &source);

    /* slot 1: one step of the foot (func_01046bb0.cpp), called by
     * FUN_01039fe0 without an argument (0x1041188) */
    virtual void FUN_01045f90();

    /* derived names: the normal's angle from the axis and the axis that turns it back, in line in
     * FUN_01045f90 (0x1046512 to 0x1046595, 0x10465ed to 0x104661e) and, the same six reads in the
     * same order, in FUN_0128d040 (0x128d5fd to 0x128d61b). That they are bodies of the foot's own
     * is INFERRED: both callers make the normal's address for the first time behind both, beside
     * the call that needs it (0x10467d0; 0x128d8ee), and make it anew later (0x1046a1c; 0x128d9f6,
     * 0x128da32) */
    float degreesFromAxis() const;
    Float4A axisOfReturn() const;

    const Track016d54f8 *track; /* +0x8 */
    Frame016c1128 frame;        /* +0x10 */
    Vector4Loop axis;           /* +0x30: the rotation's y axis (FUN_01045f00) */
    Vector4Loop unknown40;      /* +0x40: zero from the constructor (0x1036409) */
    float height;               /* +0x50: added to the plane's height (0x1045d4c) */
    float upright;              /* +0x54: the share of the way back to the axis (0x10464fb) */
    Vector4Loop place;          /* +0x60: its y the height walked to */
    Vector4Loop normal;         /* +0x70 */
    float walkedHeight;         /* +0x80: walked by FUN_01047160 (0x1046a0b) */
    Vector4Loop walked;         /* +0x90: walked by FUN_01047230 (0x1046a46) */
    int isLimited;              /* +0xa0: the normal held to the axis (0x104606d) */
    Frame016c1128 frames[2];    /* +0xb0: not traced */
    float lowest;               /* +0xf0: the place's least height (0x10468e9) */
    float lowestShare;          /* +0xf4 */
    Vector4Loop last; /* +0x100: the place before the walk's height is taken (0x1046a20) */
};

static_assert(sizeof(Foot016c0f58) == 0x110, "Foot016c0f58: 0x110 bytes");

/* derived names: where a foot is on its way to its plane, at +0x1120 one for
 * each foot: the position the walk FUN_01047230 is called on in place
 * (0x1045e7d), its own vector type; the rotation as Frame016c1128's */
struct FootGoal01045bf0 { /* derived name */

    /* the position set whole, an aligned store in FUN_01034670 */
    FootGoal01045bf0()
    {
        position = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        rotation.xyzw = VECTOR_W.floats();
    }

    FootGoal01045bf0 &operator=(const Frame016c1128 &o)
    {
        position = o.unknown0;
        rotation = o.unknown10;
        return *this;
    }

    Vector4Loop position; /* +0x0 */
    Quaternion rotation;  /* +0x10 */
};

/* derived names: the plane a foot stands on, 0x30 bytes, one for each foot at
 * +0x10c0: a point, a normal (the unit's VECTOR_Y until one is found, four
 * floats copied lane by lane) and four ints; put back by FUN_01035ba0 at
 * 0x10391bd as the constructor leaves it */
struct FootPlane010391bd { /* derived name */

    FootPlane010391bd() : point(0.0f, 0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f, 0.0f)
    {
        normal = Float4A(VECTOR_Y);
        flags = 0;
        unknown24 = 0;
        unknown28 = 0;
        unknown2c = 0;
    }

    Float4A point;  /* +0x0 */
    Float4A normal; /* +0x10 */
    u32 flags;      /* +0x20: bit 1 tested (0x1038f67) */
    int unknown24;  /* +0x24 */
    int unknown28;  /* +0x28 */
    int unknown2c;  /* +0x2c: 0 or 1 */
};

struct FootHits; /* derived name: func_01046bb0.cpp */

/* derived names: the class whose vtable is at 0x016c0ed8
 * (config/vtables.derived.base.txt, stored by FUN_01034670), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_010351b0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_010305e0 takes the
 * first type of the pair at 0x5ad01b8 (0x1820 bytes). Its fields are traced
 * where its constructor, its destructor, FUN_01035ba0 and FUN_01039fe0 use
 * them. */
class Object016c0ed8 : public FadeModelBase013d4610 /* derived name */
{
  public:
    /* FUN_01034670 (func_01046bb0.cpp, the unit whose VECTOR_W it reads) */
    Object016c0ed8(const Name &name);
    virtual ~Object016c0ed8();

  private:
    /* +0x194: in the tail padding of Object013cd320; zero from the constructor */
    struct Head { /* derived name */
        u8 unknown194[0x18];
        int unknown1ac; /* +0x1ac: with it the step is not taken (0x1035eb1) */
        int rate1b0;    /* +0x1b0: derived names, the rate's two words (0x1035f59, 0x1035fa4) */
        int rate1b4;    /* +0x1b4 */
    } unknown194;

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u32 DebugFlag;                 /* +0x1c0 */
    u32 DisableFlag;               /* +0x1c4 */
    float _3rays_velo_threshold;   /* +0x1c8 */
    float _sloperunDeform_rate;    /* +0x1cc */
    float _pred_up_delay;          /* +0x1d0 */
    float _pred_down_delay;        /* +0x1d4 */
    float _pred_pos_dist_scale;    /* +0x1d8 */
    float _pred_plane_check_angle; /* +0x1dc */
    float _inside_cage_body_coef;  /* +0x1e0 */
    float _pred_after_threshold;   /* +0x1e4 */
    float _ray_offs_land;          /* +0x1e8 */
    float _ray_length_diff_P;      /* +0x1ec */
    float _ray_length_diff_M;      /* +0x1f0 */
    float _ray_length_stand_P;     /* +0x1f4 */
    float _ray_length_stand_M;     /* +0x1f8 */
    float _ray_length_run_P;       /* +0x1fc */
    float _ray_length_run_M;       /* +0x200 */
    float _ray_length_land_P;      /* +0x204 */
    float _ray_length_land_M;      /* +0x208 */
    float _ray_length_edge_P;      /* +0x20c */
    float _ray_length_edge_M;      /* +0x210 */
    float _ray_length_cage_P;      /* +0x214 */
    float _ray_length_squat_P;     /* +0x218 */
    Name name21c;                  /* +0x21c: set by the constructor, released by the destructor */
    bool unknown220;               /* +0x220: false from the constructor; not traced */
    int unknown224;                /* +0x224: -1 from the constructor; not traced */
    int unknown228;                /* +0x228: -1 from the constructor; not traced */
    int active22c;                 /* +0x22c: cleared by the destructor where it is set */
    int unknown230;                /* +0x230: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x238: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x240: the object whose slot 5 made it (FUN_01045500) */
    /* +0x248: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

  private:
    Object016b85e0 *unknown250; /* +0x250: the context's node (0x1035c65) */
    void *unknown258;           /* +0x258: the owner's at +0xb8 (0x1035c84) */
    /* +0x260: the owner twice (0x1035e78, 0x1035e7f), the second as the class it is: its words
     * at +0x198, +0x1d4 and +0x1cb0 are reached through it (0x1039ca7, 0x1039c01, 0x1039f57) */
    Owner00f707b0 *unknown260;
    FadeOwned01052d30 *unknown268;
    Track016d54f8 track270;                  /* +0x270 */
    Array01343a80<Foot016c0f58> feeta90;     /* +0xa90: two from FUN_01035ba0 */
    Slope01281273 slopeab0;                  /* +0xab0 */
    FrameRecord01046bb0 recordb60;           /* +0xb60 */
    FrameRecord01046bb0 recordbd0;           /* +0xbd0 */
    Array01343a80<Entry01288cff> entriesc40; /* +0xc40: two from FUN_01035ba0 */
    Object016d5418 trackc60;                 /* +0xc60 */
    Track016d5458 trackd50;                  /* +0xd50 */
    Track016d5458 tracke90;                  /* +0xe90 */
    /* +0xfd0 to +0x117f: what the edge's and the landing's checks keep; set
     * where FUN_01035ba0 makes the object ready (0x10372f1 to 0x1037575) */
    float unknownfd0;
    int unknownfd4; /* +0xfd4: a bone's index */
    u8 unknownfd8[0x8];
    Float4A unknownfe0; /* +0xfe0: zero from the constructor */
    Float4A unknownff0; /* +0xff0: zero from the constructor */
    u8 unknown1000[0x4];
    float unknown1004;
    int unknown1008[11]; /* +0x1008 to +0x1033: flags and counts, 0 or 1 */
    float unknown1034;   /* +0x1034: compared with 0.00001 (0x10469cc) */
    u8 unknown1038[0x8];
    Float4A unknown1040; /* +0x1040: zero from the constructor */
    Float4A unknown1050; /* +0x1050: zero from the constructor */
    /* +0x1060: the condor's CondorPaVariableExt, held as the search hands it out (0x1037498) */
    Object01343880 *unknown1060;
    u8 unknown1068[0x8];
    Frame016c1128 frames1070[2];
    int unknown10b0; /* +0x10b0: -1 where no foot holds the edge */
    u8 unknown10b4[0xc];
    FootPlane010391bd planes10c0[2]; /* +0x10c0: one for each foot */
    FootGoal01045bf0 goals1120[2];   /* +0x1120: one for each foot */
    float unknown1160;
    float unknown1164;
    float unknown1168;
    int unknown116c[2];   /* +0x116c: one for each foot */
    float unknown1174[2]; /* +0x1174: one for each foot */
    float unknown117c;    /* +0x117c: 30 from FUN_01035ba0 (0x1037575) */
    Name name1180;        /* +0x1180: released by the destructor */
    u8 unknown1184[0xc];
    Collection012ec7e0 collections1190[2]; /* +0x1190, +0x14c0 */
    /* +0x17f0: one for each foot, zero from the vector's own constructor (one
     * clear that stands ahead of the body's first store, 0x10350c7) and
     * stored whole (0x103764a, 0x1038881) */
    Vector4 unknown17f0[2];
    float unknown1810[2]; /* +0x1810 */
    u8 unknown1818[0x8];

  public:
    /* one of the bits of DisableFlag, read by a foot's step (0x10468c6, 0x10469bb) */
    bool isDisabled(u32 flag) const /* derived name */
    {
        return (DisableFlag & flag) != 0;
    }

    /* one of DebugFlag's bits, 0 or 1 (0x10397a7) */
    int debugBits(int bit) const /* derived name */
    {
        return (DebugFlag >> bit) & 1;
    }

    /* read by a foot's step (0x10469cc) */
    float value1034() const /* derived name */
    {
        return unknown1034;
    }

    /* the index of the model's joint with the name: the skeleton's look-up on the instance itself,
     * in line in FUN_01035ba0 (the model's word read at the call, `mov rsi, [r13+0x40]` at
     * 0x103667d, and at fourteen more sites of the three tracks' bones) */
    int jointIndex(const Name &name) const /* derived name */
    {
        return Skeleton0148a5e0::jointIndex(name);
    }

    /* where a foot stands on its plane (func_01046bb0.cpp); called for each of the two by
     * FUN_01035ba0 (0x10394cf, 0x1039512) */
    Frame016c1128 FUN_01045bf0(const FootPlane010391bd &plane, int foot,
                               float *drop); /* derived name */

    /* called by its maker's slot 5 with the context (FUN_01045500): the step (func_01046bb0.cpp) */
    void FUN_01035ba0(Context016b4560 *context); /* derived name */

    /* its first pass, 46,016 bytes, called by FUN_01035ba0 alone (0x10376c9); not written */
    void FUN_01039fe0(); /* derived name */

  private:
    /* derived names: bodies in line in FUN_01035ba0 (func_01046bb0.cpp): the rate is there twice;
     * the stay holds a Name of its own (0x1037b1c to 0x1037fe2); the point under a foot,
     * inferred to be one (0x1038c3c to 0x1038e11) */
    void readRate();
    float stepLegs();
    void setUp();
    int staysPut(int foot);
    void offsetByWalk();
    void bindTo(Object016b85e0 *node);
    void layLeg(Track016d5458 leg, const FootHits &found, int foot);
    void groundFoot(int foot, const FootHits &found, int &stays, int &hits);
    Float4A underFoot(const FootHits &found, int foot, bool isHit, bool isFree,
                      const Frame016c1128 &stand) const;
};

static_assert(sizeof(Object016c0ed8) == 0x1820, "Object016c0ed8: the registered 0x1820 bytes");

#endif
