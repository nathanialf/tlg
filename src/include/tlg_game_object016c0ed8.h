/* src/include/tlg_game_object016c0ed8.h: the class whose vtable is at
 * 0x016c0ed8 (game region; docs/TARGETS.md), registered as
 * "boyA_slopeStand_Instance". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C0ED8_H
#define TLG_GAME_OBJECT016C0ED8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_collection012ec7e0.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016d7a28.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived name: the frame record of func_01046bb0.cpp
 * (tlg_game_frames013fb310.h), its frames made with that file's VECTOR_W by
 * its constructor FUN_013f3d10 */
struct FrameRecord01046bb0 : FrameRecord013ef6b0 { /* derived name */
    FrameRecord01046bb0();
};

/* derived names: the 0x110-byte element of the array at +0xa90, its vtable at
 * 0x16c0f58 (two from FUN_01035ba0, 0x10363db); the rest is not traced here
 * (slot 0 is FUN_01045f00, leaf_01045f00.cpp) */
struct Foot016c0f58 { /* derived name */
    u8 unknown0[0x110];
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

/* derived names: the class whose vtable is at 0x016c0ed8
 * (config/vtables.derived.base.txt, stored by FUN_01034670), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_010351b0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_010305e0 takes the
 * first type of the pair at 0x5ad01b8 (0x1820 bytes). Its fields are traced
 * where its constructor, its destructor, FUN_01035ba0 and FUN_01039fe0 use
 * them. */
class Object016c0ed8 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01034670 (func_01046bb0.cpp, the unit whose VECTOR_W it reads) */
    Object016c0ed8(const Name &name);
    virtual ~Object016c0ed8();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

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
    void *unknown250; /* +0x250: null from the constructor; not traced */
    void *unknown258; /* +0x258: null from the constructor; not traced */
    u8 unknown260[0x10];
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
    u8 unknown1034[0xc];
    Float4A unknown1040; /* +0x1040: zero from the constructor */
    Float4A unknown1050; /* +0x1050: zero from the constructor */
    void *unknown1060;
    u8 unknown1068[0x8];
    Frame016c1128 frames1070[2];
    int unknown10b0; /* +0x10b0: -1 where no foot holds the edge */
    u8 unknown10b4[0xc];
    FootPlane010391bd planes10c0[2]; /* +0x10c0: one for each foot */
    Frame016c1128 frames1120[2];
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
    /* called by its maker's slot 5 with the context (FUN_01045500); not traced */
    void FUN_01035ba0(Context016b4560 *context); /* derived name */
};

static_assert(sizeof(Object016c0ed8) == 0x1820, "Object016c0ed8: the registered 0x1820 bytes");

#endif
