/* src/include/tlg_game_object016a8430.h: the class whose vtable is at 0x16a8430
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8430_H
#define TLG_GAME_OBJECT016A8430_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_condorai2slidecontroller.h"
#include "tlg_game_entry0134b7a0.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_object016b2468.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"
#include "tlg_game_wallinflspace.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

class Object016b85e0;       /* tlg_game_object016b85e0.h: the scene node */
class Object002e3680;       /* tlg_game_object002e3680.h: the registered "CondorAi2ActiveMove" */
class Object016aeab0;       /* tlg_game_object016aeab0.h: an edge between two path nodes */
class Object016a85e0;       /* tlg_game_object016a85e0.h: "CondorAi2SpEdge" */
class Object016a8650;       /* tlg_game_object016a8650.h: "CondorAi2TailPulse" */
class Object016a8688;       /* tlg_game_object016a8688.h: "CondorAi2TailSupport" */
class Object016a8b90;       /* tlg_game_object016a8b90.h: "CondorTailLightControl" */
class Object016a8bc8;       /* tlg_game_object016a8bc8.h: "CondorAi2Controller" */
class Object016a8c38;       /* tlg_game_object016a8c38.h: "CondorAi2AssumedGaze" */
class Object016c7738;       /* tlg_game_object016b9108_inline.h: "CondorAi2TurnController" */
class CondorAi2ControlMode; /* tlg_game_condorai2controlmode.h */

/* derived names: what FUN_00516350 stops (its slot 6 called), two of them
 * held by the object at +0x6d0 */
class Object016ab1d8; /* derived name: tlg_game_object016ab1d8.h */

/* derived names: the record at +0xb0 of the holder below: FUN_0031de50
 * copies its word at +0x8 to a path's +0x33c */
struct Record0031de50 { /* derived name */
    u8 unknown0[0x8];
    float unknown8; /* +0x8: a float: copied with no conversion to the path's float at +0x33c */
};

/* derived names: one point of the holder's path, 0x30 bytes: the float at
 * +0x24 is what a free space reports */
struct PathPoint003c6b30 {     /* derived name */
    u8 unknown0[0x24];         /* not traced */
    float unknown24;           /* +0x24 */
    u8 unknown28[0x30 - 0x28]; /* not traced */
};

/* derived names: one space checked on the path, 0xb0 bytes: its value at
 * +0x0, free from 0 up to 1 */
struct Space003c6b30 {       /* derived name */
    float value;             /* +0x0 */
    u8 unknown4[0xb0 - 0x4]; /* not traced */
};

/* derived names: a sample's two floats, copied together (one 8-byte move,
 * 0x3cc865): one not traced and the distance the scan reached */
struct WallReach003cc680 { /* derived name */
    float unknown0;        /* +0x0 */
    float distance;        /* +0x4 */
};

/* derived names: one sample of the holder's wall scan: two vectors, then
 * the pair above. 0x30 bytes. Its copy is written member by member (the
 * vectors one aligned 16-byte move each, no 32-byte block move) */
struct WallSample003cc680 { /* derived name */

    WallSample003cc680 &operator=(const WallSample003cc680 &other)
    {
        position = other.position;
        normal = other.normal;
        reach = other.reach;
        return *this;
    }

    Float4A position;        /* +0x0 */
    Float4A normal;          /* +0x10 */
    WallReach003cc680 reach; /* +0x20 */
};

/* derived name: builds a path from a line of points; its body is not
 * written (0xab2fb0). The two pointers are the path generator's +0x3ad0 and
 * +0x3ae8 or both null */
int FUN_00ab2fb0(Array05943280<Float4A> *line, Object016ab1d8 *path, Array05943280<int> *out,
                 int *index, float length, float cutFrontLen, float totalBackLen, float interval);

/* derived names: a point recorded for display, 0x30 bytes, appended by
 * FUN_003c8210 (0x3c84ee and five more) through FUN_003d1d90: where it is,
 * the direction there and the marks set later on the last one (1: a crossing
 * there, 0x3c8aa5; 2: within the destination's angle, 0x3c9902) */
struct Record003d1d90 { /* derived name */
    Float4A unknown0;   /* +0x0 */
    Float4A unknown10;  /* +0x10 */
    int unknown20;      /* +0x20 */
};

/* derived names: what the path generator keeps of its last answer while the
 * recording is asked for (FUN_003c8210, 0x3c976e to 0x3c97b2) */
struct Recorder003c8210 {                 /* derived name */
    Array05943280<Record003d1d90> points; /* +0x0 */
    int foundCross;                       /* +0x18 */
    Float4A crossPos;                     /* +0x20 */
    Float4A approachDir;                  /* +0x30 */
    float restLen;                        /* +0x40 */
};

/* derived names: a step of the walk over a path that FUN_003ccba0 records (0x3cce2d, 0x3cd23c,
 * 0x3cd334; FUN_003cd420 too, 0x3ce06a), 0x50 bytes, appended by FUN_003d1e80. Kind 0: a path
 * point with its direction, whether the walker's line reaches it and where; kind 1: two points of
 * the path, whether the crossing between them is taken and where it is */
struct Record003d1e80 { /* derived name */

    Record003d1e80() {}

    Record003d1e80(int kind, const Float4 &from, const Float4 &to, int found, Float4A hit)
        : unknown0(kind), unknown10(from), unknown20(to), unknown30(found), unknown40(hit)
    {
    }

    int unknown0;      /* +0x0: the kind */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    int unknown30;     /* +0x30 */
    Float4A unknown40; /* +0x40 */
};

/* derived names: a point of the path made for "CondorPathGenCheckMakePath"
 * (FUN_003c9df0), kept for display: where it is and the direction there, 0x20
 * bytes moved together (0x3ca117, 0x3ca1f1) */
struct CheckedPoint003c9df0 { /* derived name */

    CheckedPoint003c9df0(const Float4A &point_, const Float4A &direction_)
    {
        for (int i = 0; i < 4; ++i)
            point[i] = point_[i];
        for (int i = 0; i < 4; ++i)
            direction[i] = direction_[i];
    }

    /* copied float by float through the subscript, as Box013398d0 and
     * Matrix01343890 are */
    CheckedPoint003c9df0(const CheckedPoint003c9df0 &o)
    {
        for (int i = 0; i < 4; ++i)
            point[i] = o.point[i];
        for (int i = 0; i < 4; ++i)
            direction[i] = o.direction[i];
    }

    Float4A point;     /* +0x0 */
    Float4A direction; /* +0x10 */
};

/* derived names: a counted object: FUN_0031de50 copies the condor's
 * reference to it at +0x6d0 and drops the copy at once (the count at +0x8
 * raised unless released, then the release, its slot 2 called at the last
 * reference: 0x31df25 to 0x31df87), then reads +0x8c, +0x90 and the record
 * at +0xb0. The registered "CondorPathGen" (0x3c50 bytes; the quoted
 * names are its registration's) */
struct Holder00301740 : Counted00c14bc0 { /* derived name */
    /* the wall scan's answer for a distance: whether two samples in a row
     * fall short of it, and the length walked to them (or past the last);
     * defined with the path generator (condorpathgen_wallscan.cpp), held in
     * line by its one caller, FUN_003cc680 */
    int wallScanResult(const float &distance, float *length); /* derived name */

    /* the answer of the space check on the path: whether a space of a point is
     * free from 0 up to but not 1, and the first such point's float at +0x24.
     * Both are stored only where one is found. In line in its one caller,
     * FUN_003c6b30, where the float moves as a word (0x3c6cf1, 0x3c6dc4) */
    void pathSpaceCheckResult(int *found, float *length) /* derived name */
    {
        const int count = points.size();
        for (int i = 0; i < count; ++i) {
            const PathPoint003c6b30 &point = points.at(i);
            for (unsigned j = 0; j < spacesPerPoint; ++j) {
                const float value = spaces[i * spacesPerPoint + j].value;
                if (value < 0.0f || value >= 1.0f)
                    continue;
                *found = 1;
                *length = point.unknown24;
                i = count;
                break;
            }
        }
    }

    /* whether the line at +0x588 (three points or more) can be walked for a
     * distance: no turn on the ground of more than 120 degrees before it. The
     * turns are measured by heading.cpp's functions: 0x3cc516 to 0x3cc52e are
     * degreesBetweenXYZ()'s order, the direction before given first. A
     * body in the class: over the inliner's cost in FUN_003cc240's unit, held
     * in line there by the link (its answer is an integer up to 0x3cc63e) */
    int canAlongLine(const float &distance) const /* derived name */
    {
        const float firstX = line588.at(0).x;
        const float firstZ = line588.at(0).z;
        float x = line588.at(1).x;
        float z = line588.at(1).z;
        Float4 heading(x - firstX, 0.0f, z - firstZ, 0.0f);
        normalizeXZ(heading);
        float length = sqrtf(lengthSquaredXZ(Float4(firstX - x, 0.0f, firstZ - z, 0.0f)));
        const int count = line588.size();
        for (int i = 1; i < count - 1; ++i) {
            const Float4A *corner = &line588.at(i); /* derived name */
            const float nextX = corner[1].x;
            const float nextZ = corner[1].z;
            Float4 next(nextX - x, 0.0f, nextZ - z, 0.0f);
            normalizeXZ(next);
            if (degreesBetweenXYZ(heading, next) > 120.0f)
                return 0;
            length +=
                sqrtf(lengthSquaredXZ(Float4(corner->x - nextX, 0.0f, corner->z - nextZ, 0.0f)));
            if (length > distance)
                return 1;
            heading = next;
            x = nextX;
            z = nextZ;
        }
        return 1;
    }

    u8 unknownc[0x80];
    float totalFrontLen; /* +0x8c: "totalFrontLen" */
    float totalBackLen;  /* +0x90: "totalBackLen" */
    float cutFrontLen;   /* +0x94: "cutFrontLen" */
    float frontFullLen;  /* +0x98: "frontFullLen" */
    u8 unknown9c[0x14];
    Record0031de50 *unknownb0; /* +0xb0 */
    u8 unknownb8[0x10];
    int suspendTick;          /* +0xc8: "suspendTick" */
    int suspendReqMakePath;   /* +0xcc: "suspendReqMakePath" */
    int readyAp;              /* +0xd0: "readyAp" */
    int readyBuild;           /* +0xd4: "readyBuild" */
    int readyExtend;          /* +0xd8: "readyExtend" */
    int readyUpdate;          /* +0xdc: "readyUpdate" */
    int readyBhvPathRefresh;  /* +0xe0: "readyBhvPathRefresh" */
    int flipDiscretePath;     /* +0xe4: "flipDiscretePath" */
    int flipFreeMoveGoalPath; /* +0xe8: "flipFreeMoveGoalPath" */
    int unknownec;            /* +0xec: set by "CondorBuildActionPath" (0x318cdb) */
    int flipTurnPath;         /* +0xf0: "flipTurnPath" */
    int flipNearSlidePath;    /* +0xf4: "flipNearSlidePath" */
    u8 unknownf8[0x4];
    int moveFront; /* +0xfc: "moveFront" */
    u8 unknown100[0x310 - 0x100];
    Float4A unknown310; /* +0x310 */
    Float4A unknown320; /* +0x320 */
    u8 unknown330[0x348 - 0x330];
    float unknown348; /* +0x348 */
    u8 unknown34c[0x3d8 - 0x34c];
    /* +0x3d8: the common path's edge the condor is on, a counted reference: the destructor clears
     * it and drops the count (0x39a062 to 0x39a08e) */
    Ref00503fb0<Object016aeab0> cmnEdge; /* derived name */
    u8 unknown3e0[0x440 - 0x3e0];
    Float4A unknown440; /* +0x440: a direction, stored whole at 0x31ea8b */
    int unknown450;     /* +0x450: set behind the direction (0x31eaa9) */
    float unknown454;   /* +0x454: the length FUN_003ce380 builds to with no fourth argument */
    u8 unknown458[0x4f8 - 0x458];
    /* +0x4f8: the line FUN_003ce380 builds from with no third argument */
    Array05943280<Float4A> line4f8;
    u8 unknown510[0x588 - 0x510];
    /* +0x588: the line "CondorCanAlongLinePath" asks about (FUN_003cc240) */
    Array05943280<Float4A> line588;
    u8 unknown5a0[0x638 - 0x5a0];
    Object016ab1d8 *unknown638; /* +0x638 */
    Object016ab1d8 *unknown640; /* +0x640 */
    u8 unknown648[0x10];
    int isActionArea; /* +0x658: "isActionArea" */
    int isSpApproach; /* +0x65c: "isSpApproach" */
    u8 unknown660[0xc];
    int isOnAwkeFromEscape; /* +0x66c: "isOnAwkeFromEscape" */
    u8 unknown670[0x6e0 - 0x670];
    /* +0x6e0: "freemovePredictAnims", +0x710: "freemovePredictCmds": emptied
     * and filled again from a script's two lists (FUN_003cb570); the lock
     * word of each is not read there */
    Array01343a80<Name> freemovePredictAnims;
    u8 unknown6f8[0x710 - 0x6f8];
    Array01343a80<int> freemovePredictCmds;
    u8 unknown728[0x75c - 0x728];
    float curAnimZProgress; /* +0x75c: "curAnimZProgress" */
    u8 unknown760[0x888 - 0x760];
    /* the check of space on the path (FUN_003c6b30): the points at +0x888,
     * the spaces from +0x8d0, a row of `spacesPerPoint` for each point */
    Array05943280<PathPoint003c6b30> points; /* +0x888 */
    u8 unknown8a0[0x8d0 - 0x8a0];
    Space003c6b30 spaces[63]; /* +0x8d0 */
    u8 unknown3420[0x34a4 - 0x3420];
    unsigned spacesPerPoint; /* +0x34a4 */
    u8 unknown34a8[0x34c0 - 0x34a8];
    /* the wall scan (FUN_003cc680): the samples, the length of a step
     * between two and the sample kept */
    Array05943280<WallSample003cc680> samples; /* +0x34c0 */
    u8 unknown34d8[0x34f4 - 0x34d8];
    float step; /* +0x34f4: "scanWallStep" */
    u8 unknown34f8[0x8];
    WallSample003cc680 kept; /* +0x3500 */
    u8 unknown3530[0x8];
    float wallInflSmplIntv; /* +0x3538: "wallInflSmplIntv" */
    u8 unknown353c[0x3578 - 0x353c];
    /* +0x3578: one for each step of the way, wallInflSmplIntv apart */
    Array05943280<WallInflSpace003d6020> wallInflSpaces; /* derived name */
    u8 unknown3590[0x36d0 - 0x3590];
    int hasWallInflSpace; /* +0x36d0 */ /* derived name */
    u8 unknown36d4[0xc];
    WallInflSpace003d6020 wallInflSpace; /* +0x36e0 */ /* derived name */
    u8 unknown3760[0x3a2c - 0x3760];
    u32 flags; /* +0x3a2c: "dispFlags" */
    u8 unknown3a30[0x3ad0 - 0x3a30];
    /* +0x3ad0, +0x3ae8: emptied and set to -1 before FUN_00ab2fb0 is given
     * both, while bit 7 of the flags is set (FUN_003ce380); elements not
     * traced */
    Array05943280<int> array3ad0;
    int unknown3ae8;
    u8 unknown3aec[0x3af0 - 0x3aec];
    /* +0x3af0, +0x3b08: the same pair for the common path's build (FUN_003ce880), whatever the
     * flags say */
    Array05943280<int> array3af0;
    int unknown3b08;
    u8 unknown3b0c[0x3b30 - 0x3b0c];
    Recorder003c8210 recorder; /* +0x3b30 */ /* derived name */
    /* +0x3b80: the steps recorded with bit 8 of "dispFlags" (0x3ccbdf), emptied with the three
     * words behind them (0x3ccbed to 0x3ccc0b) */
    Array05943280<Record003d1e80> array3b80;
    int unknown3b98;
    int unknown3b9c;
    int unknown3ba0;
    u8 unknown3ba4[0x3be8 - 0x3ba4];
    /* +0x3be8: the points of the last path checked, and a word cleared with
     * them (FUN_003c9df0, 0x3ca0d9 and 0x3ca0e3) */
    Array05943280<CheckedPoint003c9df0> checkedPoints; /* derived name */
    int unknown3c00;                                   /* +0x3c00 */
    u8 unknown3c04[0x3c50 - 0x3c04];
};

static_assert(offsetof(Holder00301740, moveFront) == 0xfc, "Holder00301740::moveFront");
static_assert(offsetof(Holder00301740, isOnAwkeFromEscape) == 0x66c,
              "Holder00301740::isOnAwkeFromEscape");
static_assert(offsetof(Holder00301740, freemovePredictCmds) == 0x710,
              "Holder00301740::freemovePredictCmds");
static_assert(offsetof(Holder00301740, curAnimZProgress) == 0x75c,
              "Holder00301740::curAnimZProgress");
static_assert(offsetof(Holder00301740, kept) == 0x3500, "Holder00301740::kept");
static_assert(offsetof(Holder00301740, unknown3ae8) == 0x3ae8, "Holder00301740::unknown3ae8");
static_assert(offsetof(Holder00301740, cmnEdge) == 0x3d8 &&
                  offsetof(Holder00301740, unknown3b08) == 0x3b08,
              "Holder00301740::cmnEdge");
static_assert(offsetof(Holder00301740, recorder) == 0x3b30 &&
                  offsetof(Recorder003c8210, crossPos) == 0x20 && sizeof(Recorder003c8210) == 0x50,
              "Holder00301740::recorder");
static_assert(offsetof(Holder00301740, array3b80) == 0x3b80 &&
                  offsetof(Holder00301740, unknown3b98) == 0x3b98 && sizeof(Record003d1e80) == 0x50,
              "Holder00301740::array3b80");
static_assert(offsetof(Holder00301740, checkedPoints) == 0x3be8 &&
                  offsetof(Holder00301740, unknown3c00) == 0x3c00,
              "Holder00301740::checkedPoints");
static_assert(sizeof(Holder00301740) == 0x3c50, "Holder00301740");

/* derived names: the class whose vtable is at 0x16a8430
 * (config/vtables.derived.base.txt, stored by FUN_002f9860 and
 * FUN_002fed80), derived from Object016b2930 (the complete destructor ends
 * `jmp 0xa8c1d0`, Object016b2930's destructor; the constructor calls its
 * constructor 0xa8b610 first): the fields up to +0x520 are that class's,
 * the scene node at +0x28 (Object01343880's), the suspend flag at +0x90,
 * the object's heap at +0x110 and the part at +0x120 among them. Slot 19
 * (FUN_00301db0) is FUN_003fcfb0 of the class at 0x16a96d0, byte for byte.
 * Slots 5 to 18 are not traced. The creator FUN_002ef8b0 allocates 0x1a90
 * bytes (`mov edi, 0x1a90` before operator new). The members from +0x530
 * are typed from the constructor's stores (FUN_002f9860); where nothing
 * reads them yet their elements are not traced. */
extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */

/* derived names: a pointer and an array, cleared together (eight at
 * +0x17f0 and one at +0x708: `vmovups xmmword [rbx+0x17f0]` over the
 * pointer and the block, then the count and capacity, the owner and the
 * lock); neither is traced. 0x20 bytes. */
struct Slot002f9860 { /* derived name */

    Slot002f9860() : unknown0(0) {}

    void *unknown0;              /* +0x0 */
    Array01343a80<int> elements; /* +0x8: elements not traced */
};

class Object016a8430 : public Object016b2930 /* derived name */
{
  public:
    /* the object when it is of this class (its type D_57cc6c8 or one
     * derived from it), else null */
    static Object016a8430 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_57cc6c8) ? static_cast<Object016a8430 *>(object) : 0;
    }

    Object016a8430(const Name &name); /* FUN_002f9860, its row named after it (D15) */
    /* FUN_002fed80, the complete destructor (leaf_002fed80.cpp).
     * FUN_00301720, slot 1, is the deleting one */
    virtual ~Object016a8430();
    /* its overrides (the vtable at 0x16a8440 holds Object016b2930's 29
     * slots; slots 17, 26 and 27 are inherited) */
    virtual void FUN_001af750();                /* slot 7; FUN_003017f0 */
    virtual void slot8();                       /* FUN_00301800 */
    virtual void reset();                       /* slot 9; FUN_00301810 (leaf_00301810.cpp) */
    virtual void slot10(float step);            /* FUN_00301ea0, not written */
    virtual void slot11(float step);            /* FUN_003073c0, not written */
    virtual void slot12(float step);            /* FUN_0030f370, not written */
    virtual void callPhysicsBgTick(float step); /* slot 13; FUN_0030fe90, not written */
    virtual void slot14(float step);            /* FUN_00307330 */
    /* slot 15, FUN_00301740: FUN_003013c0, the two parts of the holder at
     * +0x6d0 stopped (FUN_00516350), then the record +0x28 finds for the
     * key at 0x57cb848 (FUN_00c57870) handed to FUN_00c57220, its object at
     * +0x238 to FUN_002c1f50 first */
    virtual void slot15();
    virtual void FUN_0042d660();       /* slot 16; FUN_00311c80, not written */
    virtual void slot18(float step);   /* FUN_00315bf0, not written */
    virtual void beforeInterestTick(); /* slot 19; FUN_00301db0 */
    /* slot 20, FUN_00307100 (leaf_00307100.cpp) */
    virtual void slot20(float step);
    virtual void slot21(float step);                               /* FUN_0030d480 */
    virtual void slot22();                                         /* FUN_00311c20 */
    virtual void FUN_00a8eae0(void *a, void *b, void *c, void *d); /* slot 23, FUN_00312520 */
    virtual void slot24(const Source00a8fd10 *source);             /* FUN_0030d490, not written */
    virtual void slot25(void *a, void *b, void *c, void *d);       /* FUN_003128f0, not written */
    virtual void slot28(const Source00a8fd10 *source);             /* FUN_0030d9f0, not written */

    /* the part at +0x738, a reference of the caller's own: FUN_00331f60
     * raises the count and drops it again before it writes the part
     * (0x33206c to 0x332081) */
    AtomicRef0045c470<Object016a8650> part() const /* derived name */
    {
        return tailPulse;
    }

    /* the path at +0x570, a reference of the caller's own: FUN_00373310
     * and FUN_003787b0 raise the count and drop it again before they use
     * the path (0x3787f9 to 0x37885e) */
    Ref00503fb0<Object016ab1d8> path570() const /* derived name */
    {
        return part570;
    }

    /* stops every part the object holds (leaf_003013c0.cpp), the base's
     * part at +0x120 first */
    friend void FUN_003013c0(Object016a8430 *self);
    /* the script's "CondorGetTrunkPoints" reads the model (+0xc0) */
    friend int FUN_00339780(lua_State *state);

    /* the path generator's fit of the path to the navigation mesh
     * (FUN_003a7c40) reads the mesh, the paths and the perform level */
    friend class Object016a8e30;

  private:
    /* what the constructor ends with, a tail call on the object (19,627
     * bytes; not traced) */
    void FUN_002f9ed0();

    Float4A rootBonePos; /* +0x520: "rootBonePos" (regs.txt: "CondorAi2Ext") */
    /* the names slot 23 (FUN_00312520) collects from the playing states'
     * entries, and their copy from before (the Names released by the
     * destructor) */
    Array01343a80<Name> names530; /* +0x530; derived name */
    Array01343a80<Name> names548; /* +0x548; derived name */

  public:
    /* the parts FUN_003013c0 stops (FUN_00516350 on each that is set), in
     * its order: +0x120, then +0x560 to +0x668 and the two arrays. From
     * +0x560 to +0x620 and from +0x648 to +0x668 each is a counted
     * reference: the destructor FUN_002fed80 releases them, the last first
     * (0x300358 to 0x3011e2: the pointer cleared, then the count dropped),
     * +0x578 and +0x580 among them, which FUN_003013c0 leaves alone */
    Ref00503fb0<Object016ab1d8> part560; /* +0x560 */
    Ref00503fb0<Object016ab1d8> part568; /* +0x568 */
    Ref00503fb0<Object016ab1d8> part570; /* +0x570 */
    Ref00503fb0<Object016ab1d8> part578; /* +0x578 */
    Ref00503fb0<Object016ab1d8> part580; /* +0x580 */
    Ref00503fb0<Object016ab1d8> part588; /* +0x588 */
    Ref00503fb0<Object016ab1d8> part590; /* +0x590 */
    Ref00503fb0<Object016ab1d8> part598; /* +0x598 */
    Ref00503fb0<Object016ab1d8> part5a0; /* +0x5a0 */
    Ref00503fb0<Object016ab1d8> part5a8; /* +0x5a8 */
    Ref00503fb0<Object016ab1d8> part5b0; /* +0x5b0 */
    Ref00503fb0<Object016ab1d8> part5b8; /* +0x5b8 */
    Ref00503fb0<Object016ab1d8> part5c0; /* +0x5c0 */
    Ref00503fb0<Object016ab1d8> part5c8; /* +0x5c8 */
    Ref00503fb0<Object016ab1d8> part5d0; /* +0x5d0 */
    Ref00503fb0<Object016ab1d8> part5d8; /* +0x5d8 */
    Ref00503fb0<Object016ab1d8> part5e0; /* +0x5e0 */
    Ref00503fb0<Object016ab1d8> part5e8; /* +0x5e8 */
    Ref00503fb0<Object016ab1d8> part5f0; /* +0x5f0 */
    Ref00503fb0<Object016ab1d8> part5f8; /* +0x5f8 */
    Ref00503fb0<Object016ab1d8> part600; /* +0x600 */
    Ref00503fb0<Object016ab1d8> part608; /* +0x608 */
    Ref00503fb0<Object016ab1d8> part610; /* +0x610 */
    Ref00503fb0<Object016ab1d8> part618; /* +0x618 */
    Ref00503fb0<Object016ab1d8> part620; /* +0x620 */
    /* +0x628: the paths the condor was given, counted references
     * (FUN_0031db80 appends them through push's instance 0x2a8510) in an
     * array with its lock: the constructor stores the
     * owner's index at +0x638 and frees the lock at +0x63c (0x2f9954), the
     * destructor hands the array to the references' array destructor
     * 0x134f620 (0x3005da) after the reference at +0x620 is released */
    Array01343a80<Ref00503fb0<Object016ab1d8>> parts628;
    /* +0x640: a mask of the paths, bit i set for the path at i while it is
     * in use (FUN_0031db80 sets it, FUN_0031e070 clears it) */
    u64 pathMask;                        /* derived name */
    Ref00503fb0<Object016ab1d8> part648; /* +0x648 */
    Ref00503fb0<Object016ab1d8> part650; /* +0x650 */
    Ref00503fb0<Object016ab1d8> part658; /* +0x658 */
    Ref00503fb0<Object016ab1d8> part660; /* +0x660 */
    Ref00503fb0<Object016ab1d8> part668; /* +0x668 */
    /* +0x670: each handed to FUN_00c57220 and stopped, then released; its
     * lock made free by the constructor (0x2f999b) */
    Array01343a80<Ref00503fb0<Object016ab1d8>> parts670;

  private:
    Array01343a80<int> array688; /* +0x688: elements not traced */

  public:
    /* +0x6a0: "bodyBoneNames": emptied and read again from a script's list
     * (FUN_003186c0) */
    Array01343a80<Name> bodyBoneNames;

    /* +0x6b8: "CondorAi2Controller", a counted reference: the script's
     * "CondorRequestSpaceCheckByVectors" copies it for its call of
     * FUN_00370e40 (FUN_00334c40: the raise at 0x3350a9) */
    Ref00503fb0<Object016a8bc8> CondorAi2Controller;

    /* +0x6c0: "CondorAi2SlideController", a counted reference: the script's
     * "CondorSlideSpaceCheck" copies it for each call (FUN_00335e80: the
     * raise at 0x336283, the drop after FUN_00371830) */
    Ref00503fb0<class CondorAi2SlideController> CondorAi2SlideController;

  private:
    /* +0x6c8: "turnController" (leaf_002efa10.cpp), emptied by exchange in
     * the destructor (0x2feec4) */
    AtomicRef0045c470<Object016c7738> turnController;

  public:
    /* +0x6d0: "CondorPathGen", a counted reference: FUN_0031de50 copies it
     * (the copy's raise, raiseReference, inlined at 0x31df25) */
    Ref00503fb0<Holder00301740> CondorPathGen;

  private:
    u8 unknown6d8[0x10];
    int pathReady;      /* +0x6e8: registered */
    int isRespawn;      /* +0x6ec: registered */
    int isPartsChanged; /* +0x6f0: registered */
    u8 unknown6f4[0x4];

  public:
    /* +0x6f8: "Ai2AreaInformation", a counted reference: the destructor
     * empties it and drops its count (0x2ffff2), and FUN_002e9a20 copies it
     * (the raise at 0x2e9c54) */
    Ref00503fb0<Object016b2468> Ai2AreaInformation;
    /* +0x700: "isAreaInfoEnable" (regs.txt); FUN_00336820 reads the area
     * information only when it is 1 */
    int isAreaInfoEnable;

  private:
    u8 unknown704[0x4];
    /* +0x708: a counted reference: the destructor clears it and drops the
     * count (0x2fff6d: `mov qword [r12+0x708], 0; cmp dword [r14+8],
     * 0xdeadc0de`); its object is not traced */
    Ref00503fb0<Object016b9108> held708;

  public:
    /* +0x710: "controlModes", registered as references (kind 0xc, flags
     * 0x10000) to condorAi2ControlMode (leaf_002efa10.cpp): the typed
     * layer over the references, the modes a script adds (FUN_002ef2b0
     * appends one through the layer's push() over the class, FUN_002ef7f0,
     * its one call at 0x2ef59c); its lock
     * made free by the constructor; the destructor releases each in
     * line (0x2ffe65 to 0x2fff23) */
    RefArray0134f620<CondorAi2ControlMode> controlModes;

    /* a reference to the mode appended to the modes (FUN_002ef7f0, the
     * layer's push()); its body
     * is tlg_game_condorai2controlmode.h's. FUN_002ef2b0's frame holds the
     * reference's temporary before its own locals (-0xf8) */
    inline void addControlMode(CondorAi2ControlMode *mode); /* derived name */

  private:
    /* three Names, released by the destructor (0x2ffda2 to 0x2ffe59) */

  public:
    Name name728; /* +0x728: not registered; held against a name by FUN_01114f30 (0x1118c85) */

  private:
    Name aiModeName;       /* +0x72c: registered */
    Name movementModeName; /* +0x730: registered */
    u8 unknown734[0x4];
    /* +0x738: "tailPulse", a counted reference, emptied by compare-and-swap
     * in the destructor (`lock cmpxchg qword [rdx], rcx` at 0x2feff6), as
     * "tailSupport" is (0x2ff074) */
    AtomicRef0045c470<Object016a8650> tailPulse;
    AtomicRef0045c470<Object016a8688> tailSupport; /* +0x740 */
    void *unknown748; /* +0x748: null from the constructor; not traced */
    void *unknown750; /* +0x750: null from the constructor; not traced */
    /* +0x758: "beakAnim", released the plain way (0x2ffb22) */
    Ref00503fb0<class CondorBeakColorAnim> beakAnim;

  public:
    /* +0x760: the object FUN_002359b0 sets, read through a counted
     * reference (raised and dropped around the read at 0x235a9f) */
    Ref00503fb0<Object016a8b90> target() const /* derived name */
    {
        return tailLightControl;
    }

  private:
    Ref00503fb0<Object016a8b90> tailLightControl; /* +0x760: registered */
    /* the next four by their registered names, each emptied by exchange in
     * the destructor (0x2ff1ac to 0x2ff3c0) */
    AtomicRef0045c470<Object016a8c38> assumedGaze;                                 /* +0x768 */
    AtomicRef0045c470<Object016a85e0> spEdge;                                      /* +0x770 */
    AtomicRef0045c470<class CondorAi2SmallAnimalRecognizer> smallAnimalRecognizer; /* +0x778 */
    AtomicRef0045c470<Object002e3680> activeMove;                                  /* +0x780 */
    int motionChannel;                                                             /* +0x788 */
    int stopChannel;                                                               /* +0x78c */
    void *unknown790;       /* +0x790: null from the constructor; not traced */
    int isIdlingTurnEnable; /* +0x798: registered */
    int unknown79c[10];     /* +0x79c: cleared together by reset(); not traced */
    int performLevel;       /* +0x7c4: registered; FUN_003a7c40 leaves the path alone at 1 */
    /* +0x7c8: from the constructor's stores (the 512 buckets and the pool's lists cleared, 0x200
     * buckets of 0x18-byte entries, no entries) and the destructor's call of the table's clear()
     * (0x134b7a0) when it holds any (0x2ff7d7) */
    NameTable<Entry0134b7a0, 512> table7c8; /* derived name */
    int isAutoGearChangeEnable;             /* +0x17e8: "isAutoGearChangeEnable" */

  public:
    u32 approachFlags; /* +0x17ec: "approachFlags" */

  private:
    Slot002f9860 slots17f0[8]; /* +0x17f0 */
    int unknown18f0;           /* +0x18f0: zero from the constructor; not traced */
    int unknown18f4;           /* +0x18f4: zero from the constructor; not traced */
    u8 unknown18f8[0x28];
    Array01343a80<int> array1920; /* +0x1920: elements not traced */
    Array01343a80<int> array1938; /* +0x1938: elements not traced */
    u8 unknown1950[0x30];
    Array01343a80<int> array1980; /* +0x1980: elements not traced */
    Array01343a80<int> array1998; /* +0x1998: elements not traced */
    Array01343a80<int> array19b0; /* +0x19b0: elements not traced */
    u8 unknown19c8[0x2c];

  public:
    /* +0x19f4: flags; with 0x10 "CondorRequestSpaceCheck" looks at the path's
     * rest ahead (FUN_00334620, 0x3348b3) */
    unsigned unknown19f4;

  private:
    u8 unknown19f8[0x48];
    int unknown1a40; /* +0x1a40: zero from the constructor; not traced */
    u8 unknown1a44[0xc];
    Float4A unknown1a50; /* +0x1a50: zero from the constructor; not traced */
    Vec4 unknown1a60;    /* +0x1a60: the unit's VECTOR_W, copied from +0x1a70 */
    Vec4 unknown1a70;    /* +0x1a70: the unit's VECTOR_W, set lane by lane */
    Float4 unknown1a80;  /* +0x1a80: zero from the constructor; not traced */
};

/* a path not in use, its index through `index`: the first whose bit is
 * clear, else one made and appended while there are fewer than 64
 * (leaf_0031db80.cpp) */
Object016ab1d8 *FUN_0031db80(Object016a8430 *condor, unsigned long *index); /* derived name */

#endif
