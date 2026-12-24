/* src/include/tlg_game_object016a7be0.h: the class whose vtable is at 0x16a7be0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7BE0_H
#define TLG_GAME_OBJECT016A7BE0_H

#include "tlg_libc.h"

#include "tlg_game_array01343a80.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016c7348.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: an element of the array of pointers at +0x220 of
 * Object016a7be0, given back with a plain delete (0x14b0248, no virtual
 * call) after the counted reference at +0x68 is released; the rest is not
 * traced */
struct Entry016a7be0_220 { /* derived name */
    u8 unknown0[0x68];
    Ref00503fb0<Object016b9108> reference68; /* +0x68 */
};

/* derived names: the class whose vtable is at 0x16a7be0
 * (config/vtables.derived.base.txt, stored by FUN_0029b9c0 FUN_0029c360), 0x3b0 bytes
 * (`mov edi, 0x3b0` before operator new in its creator FUN_00297ae0),
 * derived from Object016b9108 (its constructor FUN_0029b9c0 first calls
 * 0xcb6310, that class's constructor; the destructor FUN_0029c360 ends in
 * that class's body, its vptr and the names at +0x10 and +0xc) through the
 * component class: the executable registers it as "Ai2SurfaceAbstractExt"
 * (type record 0x57caf68, 0x3b0 bytes, parent "EntityExt", its fields' names
 * the registration's), and its users
 * find it among a node's components (FUN_00307100). The
 * constructor also makes three members of the Object0134a810 family in
 * line: at +0x240 Object0134a810 itself (vtable 0x16c7328, kind 1, the one
 * the destructor tears down), at +0x2d0 Object016c7348 (kind 0xc) and at
 * +0x310 Object016c7368 (kind 2), whose destructors leave nothing. The
 * arrays are Array01343a80 (the constructor stores 0 at +0x14 of each),
 * their elements typed from the destructor (the 16-byte alignment of
 * basePath's reallocation, 4 for the others); the floats and the ints from
 * the script functions that read them (leaf_002a1b60.cpp). */
class Object016a7be0;

/* the average level of a track between two times (leaf_0029e4a0.cpp): both
 * clamped to [0, length]; 0 unless the mode is 1 and the first is below the
 * second */
int FUN_0029e4a0(int mode, const Array01343a80<float> &levels, float *average, float length,
                 float from, float to, float step); /* derived name */

/* the lowest and the highest level of a track between two times
 * (leaf_0029e4a0.cpp): both clamped to [0, distance]; 0 unless isReady is 1
 * and the first is below the second; with the mode set, the levels between
 * them count where they are above 0 */
int FUN_0029e280(Object016a7be0 *track, const Array01343a80<float> &levels, float *minimum,
                 float *maximum, int mode, float from, float to, float step); /* derived name */

class Object016a7be0 : public Object01343880 /* derived name */
{
  public:
    Object016a7be0(const Name &name); /* FUN_0029b9c0 */
    virtual ~Object016a7be0();

    /* once: another surface made for the reference at +0x238, of this one's
     * asset, and the eight arrays emptied and put on the AI's heap */
    virtual void slot9(); /* derived name; FUN_0029ce80 */

    /* the points of a path taken over, or sampled from one at
     * each floorHeightInterval; bit 0 of flags1fc set when they are a path. FUN_003073c0 calls both on
     * the component its assetName finds (0x30c824, 0x30c8f8) */
    void setPathPoints(const Array01343a80<FieldVector> &points); /* derived name; FUN_0029db90 */
    void samplePath(Object016ab1d8 *path);                        /* derived name; FUN_0029d610 */

    /* along basePath: the point and the direction a length from its start (0
     * for none), and how far along it the point nearest to another lies
     * (leaf_0029dd30.cpp) */
    void pathPointAt(Float4A &point, float along) const;           /* derived name; FUN_0029dd30 */
    int pathDirectionAt(Float4A &direction, float along) const;    /* derived name; FUN_0029e080 */
    void pathDistanceTo(const Float4A &point, float &along) const; /* derived name; FUN_0029deb0 */

    /* the point halfway between the two margins (leaf_0029e4a0.cpp) */
    void middleAt(Float4A &point, float along) const; /* derived name; FUN_0029e630 */

    Name assetName; /* +0x34: "assetName" */

  private:
    Name heightNavMeshName; /* +0x38: "footstep_nm" */
    Name widthNavMeshName;  /* +0x3c: "condor_nm" */
    float maxDistance;      /* +0x40 */
    float maxWith;          /* +0x44 */
    float ceilDistance;     /* +0x48 */
    float ceilStartHeight;  /* +0x4c */
    Float4A heightExtent;   /* +0x50 */
    Float4A widthExtent;    /* +0x60 */

  public:
    float floorHeightInterval; /* +0x70: the time of one gear limit (FUN_002a1b60) */
    float ceilHeightInterval;  /* +0x74 */
    float widthInterval;       /* +0x78: the time of one width (FUN_002a2030) */
    float gearStride;          /* +0x7c */
    int flags;                 /* +0x80: bit 3 tested by FUN_002a1b60, bit 2 by FUN_002a1e10 */

  private:
    /* the elements of the arrays below are not traced but where typed */
    Array01343a80<u32> widthGearThresholds;             /* +0x88 */
    Array01343a80<u32> ceilHeightGearThresholds;        /* +0xa0 */
    Array01343a80<u32> floorMinMaxGapGearThresholds;    /* +0xb8 */
    Array01343a80<u32> floorGradientUpGearThresholds;   /* +0xd0 */
    Array01343a80<u32> floorGradientDownGearThresholds; /* +0xe8 */
    float currentMinWidth;                              /* +0x100 */
    float currentMaxWidth;                              /* +0x104 */
    float currentMinCeilHeight;                         /* +0x108 */
    float currentMaxCeilHeight;                         /* +0x10c */

  public:
    int isReady; /* +0x110: FUN_002a1b60 answers nothing while it is 0 */

  private:
    /* +0x118: registered as vectors (kind 7); four named lanes, not an
     * array: a point of it in a function's frame stands below the guarded
     * objects (0x29e66b, 0x29e681), its w moved as an int (0x29e0b9) */
    HeapArray0029ce80<Float4A> basePath;
    /* +0x130, not registered: the points of a path (16 bytes each, copied
     * whole, 0x29d8bb), written by FUN_0029db90 and FUN_0029d610 */
    Array01343a80<FieldVector> pathPoints; /* derived name */
    /* registered as floats (kind 4), as widths and gearLimits are */
    HeapArray0029ce80<float> floorHeights;      /* +0x148 */
    HeapArray0029ce80<float> validFloorHeights; /* +0x160 */
    HeapArray0029ce80<float> ceilHeights;       /* +0x178 */

  public:
    /* one level per step of widthInterval, read by FUN_0029e630 */
    HeapArray0029ce80<float> rightMargins; /* +0x190 */
    HeapArray0029ce80<float> leftMargins;  /* +0x1a8 */

    /* +0x1c0 and +0x1d8: two tracks of levels, one per step (FUN_002a2030,
     * FUN_002a1b60); indexed through at(int) under an unsigned counter
     * (`movsxd` at 0x2a21c0 and 0x2a1d6e) */
    HeapArray0029ce80<float> widths;
    HeapArray0029ce80<float> gearLimits;

    /* the distance along the second track from `from` up to the first step
     * inside [from, to] whose limit is below `level`, or `to - from` when
     * there is none ("Ai2CheckPathGearLimit", the string registered with
     * FUN_002a1b60 at 0x22278e): the three are arguments by value,
     * read in their order before the walk (0x2a1d05, 0x2a1d0d, 0x2a1d23), the
     * level already a whole number (rounded down ahead of the interval's
     * read, 0x2a1d2f) */
    float distanceAbove(float from, float to, unsigned level) const /* derived name */
    {
        float distance = to - from;
        float sum = 0.0f;
        for (unsigned i = 0; i < gearLimits.size(); ++i) {
            const float at = (float)i * floorHeightInterval;
            if (at >= from && at <= to) {
                if (gearLimits.at(i) < level) {
                    distance = sum;
                    break;
                }
                sum += floorHeightInterval;
            }
        }
        return distance;
    }

    /* the lowest level of the first track between two times, the highest
     * one left (its own slot beside the readers', 0x2a163d: an inlined
     * local) */
    int lowestLevel(float from, float to, float *minimum) /* derived name */
    {
        float maximum = 0.0f;
        return FUN_0029e280(this, widths, minimum, &maximum, 1, from, to, widthInterval);
    }

    /* the highest level of the first track between two times, the lowest
     * one left (its own slot beside the readers', 0x2a185d: an inlined
     * local) */
    int highestLevel(float from, float to, float *maximum) /* derived name */
    {
        float minimum = 0.0f;
        return FUN_0029e280(this, widths, &minimum, maximum, 1, from, to, widthInterval);
    }

    /* the average level of the first track between two times at a step: the
     * caller reads the step with the times, before the mode and the length
     * read here (0x2a1f7f, then 0x2a1f84 and 0x2a1f8a; FUN_002a1e10) */
    int averageLevel(const Array01343a80<float> &levels, float from, float to, float step,
                     float *average) /* derived name */
    {
        return FUN_0029e4a0(isReady, levels, average, distance, from, to, step);
    }

    /* the lowest level of the second track between two times floored to a
     * whole gear, whether there is one: both levels in its own slots, ahead
     * of the caller's (0x2a1a73: the inlined locals at -0x8c and -0x90, the
     * object's at -0x98); converted as an unsigned (`vcvttss2si r14`, 64
     * bits; FUN_002a1920) */
    int lowestGear(float from, float to, unsigned *gear) /* derived name */
    {
        float minimum = 0.0f;
        float maximum = 0.0f;
        if (!FUN_0029e280(this, gearLimits, &minimum, &maximum, 0, from, to, floorHeightInterval))
            return 0;
        *gear = floorf(minimum);
        return 1;
    }

    float distance; /* +0x1f0: the first track's length, handed to FUN_0029e4a0 (FUN_002a1e10) */
    float frontExtension; /* +0x1f4 */
    float backExtension;  /* +0x1f8 */
    /* +0x1fc: bit 0 set when pathPoints hold a path (0x29db0d, 0x29dd17), bit 4 tested by
     * FUN_002a1e10 */
    int flags1fc;

  private:
    int unknown200; /* +0x200: cleared by FUN_0029e940 as it starts (0x29ea6f) */
    Array01343a80<Ref00503fb0<Object016b9108>> references208; /* +0x208 */
    Array01343a80<Entry016a7be0_220 *> entries220;            /* +0x220 */

  public:
    /* +0x238: "Ai2SurfaceAbstractExt", a reference to another surface,
     * whose first track and length FUN_00307100 reads */
    Ref00503fb0<Object016a7be0> Ai2SurfaceAbstractExt;

  private:
    Object0134a810 member240; /* +0x240 */
    Object016c7348 member2d0; /* +0x2d0 */
    Object016c7368 member310; /* +0x310 */
};

static_assert(sizeof(Object016a7be0) == 0x3b0 &&
                  __builtin_offsetof(Object016a7be0, assetName) == 0x34 &&
                  __builtin_offsetof(Object016a7be0, widths) == 0x1c0 &&
                  __builtin_offsetof(Object016a7be0, distance) == 0x1f0 &&
                  __builtin_offsetof(Object016a7be0, Ai2SurfaceAbstractExt) == 0x238,
              "Ai2SurfaceAbstractExt's registered layout");

#endif
